/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 Mike Johnson Beats; based on the fm1-base template, Copyright (C) 2026 Charles Vestal */
#include "ogs_app_01.c"
typedef struct {
    uint32_t magic;
    int8_t octave;                       /* -4 .. +4 ((3.2.1); v0.21: -3 .. +3; do v0.20: -2 .. +2) */
    uint8_t eng;                         /* bieżący silnik */
    uint8_t rsv[2];                      /* [0] numeracja presetów (18; od 1.6.0 nieczytana), (2.0.1) 19: [1] = DRUM TUNE (DTUNE) */
    uint16_t preset[NENG_S];             /* ostatnio wczytany preset każdego silnika (nazwa na ekranie) */
    uint8_t edited[NENG_S];              /* brzmienie zmienione względem presetu */
    uint16_t np[NENG_S];                 /* ile parametrów zapisano (silnik urósł: reszta domyślna) */
    int16_t p[SET_P];
    int16_t pw[WX_N];                    /* v0.19: WAVE ponad swoje 128 miejsc (parametry 128..) */
    int16_t px[SET_PX];                  /* v0.22: silniki od VCO (ENG_POFF >= SET_P) */
} settings_t;
_Static_assert(sizeof(settings_t) <= PLAT_STORE_MAX, "ustawienia: jeden obiekt");
static settings_t set;
#include "ogs_app_02.c"
void app_render(int32_t *lr, uint32_t n, uint32_t master_q12)
{
    static float bl[APP_BLOCK], br[APP_BLOCK];
    const engine_t *e;
    static float hx[2], hy[2], eq_g;         /* SPEAKER EQ: górnoprzepustowy ok. 150 Hz (mały głośnik nie charczy) */
    float gain = mt_void ? 0.0f : (float)master_q12 / 4096.0f * 7500000.0f;   /* (v1.1.2) pusta scena: cisza (gain_now wygładza) */
    uint32_t i, done = 0, w = scope_w;
    int sc = scope_on && !mt_void && !SC_FRZ, eq = glob.g[G_SPKEQ], fading, want;   /* (SC_FRZ: testy symulatora, FM1 0) */
    const int sco = sc && (!mt_on || scope_tap == 2u);   /* (2.3, R1 a) widmo z wyjścia: SOLO, w MULTI strona EQ w MASTER */
    const uint32_t st = (uint32_t)(sc && scope_st);   /* (3.3.0) strona IMAGER: L, P na zmianę (scope_tap_put: scope_sb) */
    float pk = 0.0f;
    const uint32_t bt0 = plat_ticks24();     /* (2.0.0) czas bloku: ogs_blk_t (koniec funkcji) */
#if OGS_PERF
    e0_begin();                              /* (2.3, E0) build pomiarowy: liczniki (ogs_e0.c) */
#endif
#if OGS_BLKPROF
    bp_begin(bt0);
#endif
#if OGS_BENCH || defined(PLAT_WEB)
    xclk_blk(bt0);                           /* (runda 4) przerwy wg zegara (build pomiarowy, symulator) */
#endif
    ogs_bt0 = bt0;                           /* (2.1.0) termin nowych nut WAVE (ogs_wt.c wt_dl) */
    scope_sb = (uint8_t)st;                  /* (3.3.0) tryb bufora w tym bloku (scope_tap_put) */
    ogs_elast = ogs_elast_now;               /* (2.1.0) WAVE / PHASE mogły ściąć unison w poprzednim bloku (ogs_engine.h) */
    ogs_elast_now = 0;
    ogs_multi = ogs_wt_lin = mt_on;          /* (2.3) WAVE w MULTI liniowo jak 2.2.0 (ogs_wt_dsp.c JW_ON) */
    {                                        /* (2.2.0, przegląd) ostatnia deska: trzy bloki z rzędu ponad czas (ogs_engine.h ogs_force) */
        static uint8_t ovn;
        static uint32_t ovx;                 /* (runda 4, przegląd 3) przerwy z fm1-base przy poprzednim bloku */
#ifdef PLAT_WEB
        const uint32_t xr = plat_xruns() + web_xr;   /* (testy: udawane przerwy, ogs_xrset) */
#else
        const uint32_t xr = plat_xruns();    /* (FM1: przerwa już od ok. 99 % — blok 98-99 % z przerwą zerował licznik „3 z rzędu”;
                                              * symulator: 0, bez zmian) blok ponad czas = >= 100 % albo przerwa w poprzednim bloku */
#endif
        ovn = ogs_blk_t >= 100u * OGS_TPCT || (xr != ovx && ogs_blk_t >= OGS_HGO_PCT * OGS_TPCT)   /* (2.2.0-rc1, przeglądy rundy 4)
                                              * przerwa liczy się tylko przy bloku >= 97 %: zapis flasha w trakcie grania (zmiana
                                              * wzoru, SAVE sceny; soft_write / soft_erase wyłączają przerwania) i plat_lock spóźniają
                                              * start renderu — przy scenie 92-96 % bez przeciążenia trzy takie przerwy włączały ostatnią
                                              * deskę (NO CPU, trzymane w dół); dev7a nie reagował */
              ? (uint8_t)(ovn < 255u ? ovn + 1u : ovn) : 0u;
        ovx = xr;
        ogs_force = ovn >= 3u;
    }
    ogs_q = mt_q_begin();                    /* (2.2.0, ochrona MULTI, etap 4) poziom jakości z przewidywania (bez czasu bloku: 0); (runda 2)
                                              * też SOLO (w górę z app_overload) */
#if OGS_BENCH
    if (mt_qw != 0x7Fu)
        ogs_q = mt_qw;                       /* (pomiar 0x2F: wymuszony) */
#endif
#ifdef PLAT_WEB
    if (web_q)
        ogs_q = web_q;                       /* (testy: wymuszony, ogs_qset; też SOLO) */
#endif
    ogs_fx_q = ogs_q;                        /* (runda 2) łańcuch SOLO: stopień 1 (LO-FI); ścieżki MULTI: też w mt_track_prep */
    if (mt_seen != mt_ver || mt_xs < 0.0f || mx_hold) {   /* (v0.64) MULTI: zmiana trybu / ścieżek po przygaszeniu wyjścia;
                                                           * (v1.4.0) mx_hold: cicho, aż UI zapisze bliźniaki */
        if (((!mt_on && eng_play >= NENG) || mt_xg <= 0.0f) && !mx_hold) {   /* (start: od razu) */
            mt_seen = mt_ver;
            mt_apply();
            mt_xs = 1.0f;
        } else {
            mt_xs = -1.0f;
        }
    }
    if (rsm_apply()) {                        /* (2.0) SAMPLE REC: pamięć nagrania z puli efektów / z powrotem — pula od nowa */
        if (mt_on)
            mt_ver++;
        else
            ogs_fx_arena_give();
    }
    i = set.eng;                             /* zmiana silnika: nowy do wspólnego RAM, zanim cokolwiek zagra */
    if (i >= NENG)                           /* (ustawienia w trakcie wczytywania) */
        i = eng_play < NENG ? eng_play : ENG_MOOG;
    if (mt_on) {                             /* MULTI: wybrana ścieżka gra jako „silnik”, bez wymiany RAM */
        mt_focus_in();
        ly_sync();                           /* (1.8.0) KEYS LAYER: ścieżki z warstwą (po zmianie wybranej) */
        i = eng_play;
    }
    if (i != eng_play && (eng_play >= NENG || eng_fade <= 0.0f)) {
        eng_enter(i);
        eng_fade = 1.0f;
    }
    fading = i != eng_play;                  /* stary jeszcze gra: wycisza się (bez trzasku), nuty czekają na nowy */
    e = &ENG[eng_play];
    if (dk_g < 1.0f && !dk_kill && !dk_quiet_req && dk_r == dk_w && !e->sounding() && dk_epk < 1e-4f)
        dk_g = 1.0f;                         /* nic nie gra (i nic nie zostało w wyjściu): od razu pełny (atak nowej nuty) */
    dk_epk = 0.0f;
    sq_block_start(e);                       /* SEQ / ARP: start, stop, tempo */
    ogs_fx_bpm = ctl.bpm;                    /* (v0.43) STUTTER: tempo i pozycja SEQ (-1: stoi) */
    ogs_fx_dlv = 0;                          /* (3.2.0) TIME DELAY z modulacją: tylko SOLO WAVE z planem (fxm_plan) */
    ogs_fx_bend_semi = eng_bend(e);
    {                                        /* (v0.46) SYNC efektów: dodatki presetu, który gra */
        const uint8_t *x = xt_play();
        ogs_fx_sync = ((uint32_t)x[XT_SYNC] | (uint32_t)x[XT_SYNC + 1] << 8 | (uint32_t)x[XT_SYNC + 2] << 16) & FX_SYNC_SET;
    }
    ogs_fx_beat = sq.play ? ((float)(int32_t)(sq.T - sq.start_T) + sq.frac) * (1.0f / (float)SQ_PPQN) : -1.0f;
    ctl.beat = ogs_fx_beat;                  /* (1.8.0, pkt 23) LFO SYNC silników: takt (ogs_lfo_lock) */
    ctl.blk++;
    if (!fading)
        events_in();
    sq_apply(e);
    want = dk_kill || dk_quiet_req || dk_r != dk_w;
#if OGS_BLKPROF
    bp_mark(0);
#endif
#if OGS_PERF
    e0_mark(1);
#endif
    while (done < n) {
        uint32_t c = n - done > APP_BLOCK ? APP_BLOCK : n - done;
        if (mt_on) {                         /* (v0.76) MULTI: wysyłki poprzedniego bloku na drugim rdzeniu (taśma): start teraz albo
                                              * (2.2.0, szeregowanie 2) za wybraną — MINI innej ścieżki, wybrana z podziałem głosów (mt_late) */
            ogs_fx_dsync = (uint8_t)(!mt_stest[1] && glob.mfx.sync);   /* (2.2.0) SYNC wspólnego DELAY: MASTER FX, zanim ruszy zadanie
                                              * (drugi rdzeń liczył z SYNC presetu wybranej: mt_sends ustawia go dopiero za mt_mix) */
            {                                /* (2.2.0, ochrona MULTI) praca w tle: od razu, a gdy wybrana w poprzednim bloku dzieliła głosy w
                                              * sq_render — za jej pierwszym podziałem (szeregowanie 2, mt_late: już nie) */
                const uint8_t d = mt_fsp_now;
                mt_fsp_now = 0;
#if OGS_BLKPROF
                bp_late = (uint8_t)ogs_fx_sends_go(d);
#else
                ogs_fx_sends_go(d);
#endif
            }
        }
        {
            const uint32_t tf = plat_ticks24();
            if (mt_on && mt_ft >= 0) {       /* (2.2.0) prośba o ogony z poprzedniego bloku / z nut MIDI (mt_lim_on); bit zdjęty przed
                                              * renderem (przegląd: prośba z nuty po ostatnim kawałku zostaje na następny blok) */
                ogs_tail |= (uint8_t)(mt_tail >> mt_ft & 1u);
                mt_tail &= (uint8_t)~(1u << mt_ft);
            }
            mt_insq = (uint8_t)mt_on;        /* (2.2.0, ochrona MULTI) podział wybranej (ogs_cpu2_run: mt_fsp_now) */
            if (mt_on && mt_ft >= 0)         /* (2.2.0, etap 3) świeże głosy nowych nut wybranej (uczenie kosztu głosu) */
                mt_nfv[mt_ft] = (uint8_t)(mt_newv(mt_ft) > 255u ? 255u : mt_newv(mt_ft));
            sq_render(e, bl, br, c);         /* silnik; SEQ i ARP dzielą blok w chwilach nut */
            dcb_run(mt_on && mt_ft >= 0 ? (uint32_t)mt_ft : MT_N, (uint32_t)(e - ENG), bl, br, c);   /* (3.0.0, R8 J5) */
#ifdef PLAT_WEB
            if (web_tin_a > 0.0f && !mt_on)  /* (3.0.0, R8 J4) testy: sygnał zamiast silnika SOLO (przed efektami) */
                web_tin_fill(bl, br, c);
#endif
            mt_insq = 0;
            ogs_tail = 0;                    /* (2.2.0) silnik bez szkieletu go nie zeruje: nie przechodzi na inne ścieżki */
            if (mt_on && mt_ft >= 0)
                mt_tt[mt_ft] = plat_ticks24() - tf;   /* (2.1.0) czas wybranej ścieżki (mt_ncost) */
            else if (!mt_on)
                so_learn(plat_ticks24() - tf);   /* (runda 3) SOLO: koszt nowej nuty (so_pred) */
#ifdef PLAT_WEB
            if (mt_on && mt_ft >= 0 && web_ftt)  /* (2.1.2) testy: udawany (zegar symulatora stoi: 0) */
                mt_tt[mt_ft] = web_ftt * OGS_TPCT;
#endif
            if (mt_on && mt_ft >= 0)         /* (2.2.0, etap 3) koszt głosu wybranej */
                mt_vlearn(mt_ft);
        }
        if (mt_on)                           /* (2.2.0, szeregowanie 2; ochrona MULTI) praca w tle, która czekała za wybraną, rusza teraz (obok
                                              * perkusji, MINI i miksu) */
            ogs_fx_bg_kick();
#if OGS_BLKPROF
        bp_mark(1);
#endif
#if OGS_PERF
        e0_mark(2);
#endif
        if (fading || want || dk_g < 1.0f)
            for (i = 0; i < c; i++) {
                float g;
                dk_epk = fm_maxf(dk_epk, fm_maxf(fm_fabsf(bl[i]), fm_fabsf(br[i])));
                if (fading)
                    eng_fade = eng_fade > 1.0f / ENG_FADE_N ? eng_fade - 1.0f / ENG_FADE_N : 0.0f;
                dk_g = want ? fm_maxf(dk_g - 1.0f / DK_N, 0.0f) : fm_minf(dk_g + 1.0f / DK_N, 1.0f);
                g = eng_fade * dk_g;
                g = g * g * (3.0f - 2.0f * g);   /* krzywa S: łagodny początek i koniec */
                bl[i] *= g;
                br[i] *= g;
            }
        if (mt_on) {                         /* (v0.64) MULTI: reszta ścieżek; pula efektów zajęta */
            scope_tw = w;                    /* (2.3, R1 a) strona EQ ścieżki: mt_mix nadpisze kawałek tym, co za jej łańcuchem */
            if (sco)
                ;                            /* (2.3, R1 a) strona EQ w MASTER: widmo z wyjścia (niżej) */
            else if (sc && mt_silent(bl, br, c))   /* (2.2.0) wybrana cicha: (int16) 0 bez liczenia */
                for (i = 0; i < c << st; i++)
                    scope[w++ & (SC_LEN - 1u)] = 0;
            else if (sc)                     /* (v0.90, decyzja użytkownika 2026-11-03) oscyloskop: sama wybrana ścieżka (było: cały
                                              * miks, „wariował”, gdy ona milczy), przed głośnością i efektami */
                for (i = 0; i < c; i++) {
                    if (st) {                /* (3.3.0) strona IMAGER: L, P */
                        scope[w++ & (SC_LEN - 1u)] = (int16_t)(fm_clampf(bl[i], -1.0f, 1.0f) * 16383.0f);
                        scope[w++ & (SC_LEN - 1u)] = (int16_t)(fm_clampf(br[i], -1.0f, 1.0f) * 16383.0f);
                    } else {
                        scope[w++ & (SC_LEN - 1u)] = (int16_t)(fm_clampf((bl[i] + br[i]) * 0.5f, -1.0f, 1.0f) * 32767.0f);
                    }
                }
            mt_mix(bl, br, c);
#if OGS_BLKPROF
            bp_mark(2);
#endif
#if OGS_PERF
            e0_mark(3);
#endif
            ogs_fx_late = glob.mst.pp & (MS_PP_REV | MS_PP_DL);   /* (2.0) PRZED: mokre REVERB / DELAY dochodzi za MASTER */
            mt_sends(bl, br, c);             /* (v0.76) wspólne REVERB / DELAY (efekty presetów ścieżek) */
            mt_master(bl, br, c);            /* (2.0) MASTER: suma -> wysyłki PO -> [sloty bez perkusji -> + perkusja] -> PERFORM PO ->
                                              * MASTER -> wysyłki PRZED -> PERFORM PRZED */
            ogs_fx_sends_late(bl, br, c);
            if (mt_pfpre) {                  /* (2.3) PERFORM bez perkusji: nie tu (zawsze przed slotami ALL, ogs_fx_mst) */
                if (!(mt_pnd & 1u))
                    ogs_pf_render(bl, br, c);
                if (!(mt_pnd & 2u))
                    ogs_p2_render(bl, br, c);    /* (2.3, C6) PERFORM 2: za PERFORM 1, jak w PO */
            }
            if (ogs_pf_pb < 0 && !ogs_pf_st && ogs_p2_pos < 0.0f) {   /* PERFORM zmienia drogę, gdy nic nie gra (bez skoku w
                                              * dźwięku; (2.3, C6) też PERFORM 2; (2.3) i bez perkusji) */
                mt_pfpre = (uint8_t)(glob.mst.pp >> 2 & 1u);
                mt_pnd = (uint8_t)((glob.mst.pp >> MS_PP_PND & 1u) | (glob.mst.sync >> MS_SY_P2ND & 1u) << 1);   /* (2.3) */
            }
            ogs_fx_master(mt_mst >= 0 ? (uint32_t)mt_mst : (uint32_t)glob.g[G_MTMST], bl, br, c);   /* (v0.77) master; (2.0)
                                              * LIMIT z GLO zostaje na końcu, COMP przeszedł do MASTER */
            if (mt_ft >= 0)
                ogs_fx_track_meter(fx_mview ? MT_M : (uint32_t)mt_ft);   /* (v0.83) GR meter strony FX: wybrana ścieżka; (2.0) MASTER */
        } else {
            ogs_fxm_t fp;                        /* (3.2.0) LFO / ENV WAVE -> efekty: plan bloku i widok łańcucha z nim */
            const fx_slot_t *ch = fx_play();
            const uint8_t *xx = fx_xplay(), *const cx = fx_cxplay();
            ogs_fx_cx = cx;                      /* (2.1.0) kopie: ich gałki ponad 8 i SYNC */
            ogs_fx_csync = fx_csplay();
            if (fxm_solo_q(&fp, ch)) {           /* (3.3, CPU SOLO) bez przejścia sam plan WAVE jak w 3.2.1 (fxm_solo_q, ogs_app_05.c) */
                ogs_fx_mview(&fp, ch, xx, cx, -1);
                ch = fp.s;
                xx = fp.x;
                if (cx)
                    ogs_fx_cx = fp.c;
            }
            ogs_fx_render(ch, xx, bl, br, c);   /* efekty globalne za silnikiem */
            ogs_fx_cx = cx;                      /* (3.2.0) (widok był na stosie) */
            ogs_perf_solo(bl, br, c);            /* (3.3, Mike 2026-12-22) PERFORM 1 i 2 także w SOLO (v0.74-3.2: tylko MULTI): za łańcuchem,
                                                  * ten sam kod co w MULTI; pamięć z reszty puli (pf_place), PERFORM OFF: bez historii,
                                                  * wejście bit w bit; (3.3, CPU SOLO) w spoczynku bez liczenia (ogs_perf2.c) */
        }
        if (OUT_NEW)                         /* (1.7.1, użytkownik 2026-11-10: „chcę mieć jak najczystsze brzmienie naszych silników”)
                                              * wszystkie silniki, SOLO i MULTI (za MASTER): limiter -2 dB z wyprzedzeniem, za nim
                                              * wyjście liniowe (było: tanh od v0.1.0 — głośne akordy „harczały”, FM6 najbardziej) */
            ogs_fx_limit(bl, br, c, lim_th());   /* (2.0) próg z GLO */
        if (rsm.st == RSM_ARM || rsm.st == RSM_REC)   /* (2.0) SAMPLE REC: to, co gra (przed metronomem i SPEAKER EQ); SOLO: nie
                                              * SAMPLE grający nagranie (nagrałby siebie) */
            rsm_take(bl, br, c, !mt_on || mt_seen == mt_ver, mt_on || eng_play != ENG_SMP || SMP[SMP_SLOT] != SA_REC);
        sq_click_mix(bl, br, c);             /* metronom za efektami */
        if (eq || eq_g > 0.0f) {             /* SPEAKER EQ włącza się / wyłącza przenikaniem (bez trzasku) */
            if (eq_g <= 0.0f) {              /* od nowa: stan filtra z bieżącego dźwięku */
                hx[0] = bl[0];
                hx[1] = br[0];
                hy[0] = hy[1] = 0.0f;
            }
            for (i = 0; i < c; i++) {
                float yl = 0.979f * (hy[0] + bl[i] - hx[0]), yr = 0.979f * (hy[1] + br[i] - hx[1]);
                hx[0] = bl[i];
                hx[1] = br[i];
                hy[0] = yl;
                hy[1] = yr;
                eq_g = eq ? fm_minf(eq_g + 1.0f / 256.0f, 1.0f) : fm_maxf(eq_g - 1.0f / 256.0f, 0.0f);
                bl[i] += eq_g * (yl - bl[i]);
                br[i] += eq_g * (yr - br[i]);
            }
        }
#ifdef PLAT_WEB
        for (i = 0; i < c; i++)              /* (3.3, testy) inf / NaN za limiterem (metronom, SPEAKER EQ; błąd 7 tools/v220_path_fuzz_faults):
                                              * licznik ogs_nfc jak przy limiterach (ogs_fx.h); dźwięk bez zmian, FM1 bez kodu */
            if (!(fm_fabsf(bl[i]) <= 3.0e38f && fm_fabsf(br[i]) <= 3.0e38f))
                ogs_fx_nfc++;
#endif
        {
            float mu = mute_g, ms = mute_req ? -1.0f / MUTE_N : 1.0f / MUTE_N;
            const int still = OUT_NEW && mu >= 1.0f && ms >= 0.0f && mt_xg >= 1.0f && mt_xs >= 0.0f
                              && gain_now + (gain - gain_now) * 0.004f == gain_now;   /* (2.2.0) bez wyciszeń, głośność stoi (krok nic
                                                  * nie zmienia): w pętli bez wygładzania i krzywych — te same liczby (bit w bit) */
            if (still && !sco && mt_silent(bl, br, c))   /* (2.2.0) blok zer: (int32) 0, szczyt bez zmian; (2.3, R1 a) sco: było sc && !mt_on */
                for (i = 0; i < c; i++)
                    lr[2 * (done + i)] = lr[2 * (done + i) + 1] = 0;
            else if (still && !sco)          /* (2.2.0) stała głośność: ta sama pętla bez wygładzania, -O2 */
                pk = ogs_mx_out(lr + 2u * done, bl, br, c, gain_now, pk);
            else
            for (i = 0; i < c; i++) {            /* (1.7.1) wyjście liniowe (szczyt z limitera -2 dB; ±1 tylko na wypadek klik / EQ) */
                float l = OUT_NEW ? fm_clampf(bl[i], -1.0f, 1.0f) : OUT_LIN ? bl[i] : fm_tanhf(bl[i]);
                float r = OUT_NEW ? fm_clampf(br[i], -1.0f, 1.0f) : OUT_LIN ? br[i] : fm_tanhf(br[i]), m = gain_now;
                pk = fm_maxf(pk, fm_maxf(fm_fabsf(l), fm_fabsf(r)));
                if (!still) {
                    gain_now += (gain - gain_now) * 0.004f;
                    m = gain_now;
                    if (mu < 1.0f || ms < 0.0f) {    /* zapis flasha: krzywa S do zera i z powrotem */
                        mu = fm_clampf(mu + ms, 0.0f, 1.0f);
                        m *= mu * mu * (3.0f - 2.0f * mu);
                    }
                    if (mt_xg < 1.0f || mt_xs < 0.0f) {   /* (v0.64) MULTI: zmiana trybu / ścieżek */
                        mt_xg = fm_clampf(mt_xg + mt_xs * (1.0f / MT_XN), 0.0f, 1.0f);
                        m *= mt_xg * mt_xg * (3.0f - 2.0f * mt_xg);
                    }
                }
                lr[2 * (done + i)] = (int32_t)(l * m);
                lr[2 * (done + i) + 1] = (int32_t)(r * m);
                if (sco) {
                    if (st)                  /* (3.3.0) strona IMAGER: L, P */
                        scope[w++ & (SC_LEN - 1u)] = (int16_t)(l * 16383.0f);
                    scope[w++ & (SC_LEN - 1u)] = (int16_t)((st ? r : l + r) * 16383.0f);
                }
            }
            mute_g = mu;
        }
        done += c;
    }
    mx_at(-1);                               /* (v1.4.0) brzmienia bliźniaków na swoje miejsca: UI widzi wybraną ścieżkę */
    if (want && dk_g <= 0.0f) {              /* przy zerze: zmiany z UI wchodzą, UI może wczytać preset */
        dk_apply();
        dk_quiet = dk_quiet_req;
    } else {
        dk_quiet = 0;
    }
    scope_w = w;
    out_lvl = mt_void ? 0.0f : pk;           /* (2.2.0, QA zapis-pusta-scena) pusta scena: wyjście wyciszone (gain 0) — efekt, który sam szumi
                                              * (LO-FI z szumem, FEEDBACK...), nie wstrzymuje zapisu (pk liczy się przed gałką MASTER) */
#ifdef PLAT_WEB
    ogs_blk_r = plat_ticks24() - bt0;        /* (2.0.0) czas tego bloku dla silników (FM1 i symulator: n = APP_BLOCK) */
    if (!ogs_blk_r)
        ogs_blk_r = web_bpct * OGS_TPCT;     /* testy: udawany czas bloku (ogs_bpct), gdy zegar stoi */
#else
    ogs_blk_r = plat_ticks24() - bt0;        /* (2.0.0) czas tego bloku dla silników (FM1: n = APP_BLOCK zawsze) */
#endif
    ogs_blk_t = ab_eff(bt0, ogs_blk_r);      /* (3.0.0, R2) BUFFER > 256: czas przerwania na blok (256: ten sam) */
#if OGS_PERF
    e0_end(lr, n);
#endif
#if OGS_BLKPROF
    bp_end(ogs_blk_r);                       /* (3.0.0, R2) profil: czas samego bloku, jak dotąd */
#endif
}
#include "ogs_app_03.c"
static __attribute__((noinline)) void text_cat(char *d, const char *s)   /* (3.3.0, napisy parami) s z NMX rozkodowany (nmx_cpy); bez
                                                  * wklejania jak text_cpy */
{
    while (*d)
        d++;
    nmx_cpy(d, s, ~0u);
}
#include "ogs_app_04.c"
static void int_text(int32_t v, char *b, int plus)
{
    char t[12];
    int n = 0;
    uint32_t u = (uint32_t)(v < 0 ? -v : v);
    do
        t[n++] = (char)('0' + u % 10u);
    while ((u /= 10u) && n < 11);
    if (v < 0)
        *b++ = '-';
    else if (plus && v > 0)
        *b++ = '+';
    while (n)
        *b++ = t[--n];
    *b = 0;
}
OGS_UIN static void pct_text(int32_t v, char *t)   /* (2.2.0, miejsce) liczba z procentem: „45%” (było int_text + text_cat w 10 miejscach;
                                                    * od CHANCE A:B 9 — wiersz CHANCE robi ch_cat) */
{
    int_text(v, t, 0);
    text_cat(t, "%");
}
#include "ogs_app_05.c"
static struct {
    char msg[2][24];
    uint32_t msg_until;
    uint32_t keys, btn;
    int32_t page;                        /* V_*, albo strona 0..npages-1 */
    int32_t grp, idx;                    /* sekcja (G_*) i miejsce w niej: numer na ekranie */
    int32_t last[NENG][G_ALL];           /* ostatnia strona każdej sekcji (każdy silnik): tam wraca jej przycisk */
    uint8_t quick;                       /* strona szybka z HOME: wraca sama po 2 s bez kręcenia */
    uint8_t more_lock;                   /* MORE włączone przyciskiem sekcji (EDIT na EDIT itd.; jak FX na FX) */
    uint32_t quick_at;
    int32_t knob;                        /* ostatnio kręcona gałka K1..K4 (0..3), -1 żadna */
    uint32_t knob_at, enc_at[NE];
    uint8_t lr_cur, lr_on;               /* (v1.3.0) MIDI LEARN: wiersz listy; nauka trwa (czeka na kontroler) */
    uint32_t scope_at;                   /* ostatnia klatka oscyloskopu HOME */
    uint32_t browse_until;               /* SELECT z HOME: do kiedy czeka na akcję */
    uint32_t dirty_at;                   /* ostatnia zmiana do zapisania samemu */
    uint8_t browse;                      /* SELECT z HOME bez żadnej akcji: po browse_until wraca do HOME */
    uint8_t sel_hold, sel_used;          /* SEL trzymany (skróty, MORE, silnik, ALL); użyty: puszczenie nie
                                          * przełącza opcji strony */
    uint32_t sel_at;                     /* kiedy SEL naciśnięty: opcję przełącza tylko krótkie kliknięcie */
    int8_t glo_sec;                      /* GLO: -1 lista sekcji, albo GS_* */
    uint8_t ab_pick;                     /* (2.3, C4) GLO > AUDIO > BUFFER wybrany gałką, czeka na SEL: 1 + wartość (0: nic)*/
    uint8_t mac_e;                       /* (1.5.0) GLO > ALGO KNOB: edytowany silnik (ALGO zmienia) */
    uint8_t glo_cur, glo_page, sy_cur;   /* kursor listy sekcji, strona w sekcji, kursor SYSTEM */
    uint8_t reset_opt, reset_sure;       /* FACTORY RESET: co (ustawienia / presety / wszystko), drugie potwierdzenie */
    uint8_t note;                        /* okno V_NOTE: SY_BACKUP albo SY_CALIB */
    uint8_t fx_slot, fx_win;             /* FX: bieżący slot 0..7, pierwszy z czterech widocznych w łańcuchu */
    uint8_t fx_m;                        /* (2.0) MULTI: strona MASTER (sloty glob.mst; HOME: z powrotem na stronę FX) */
    uint8_t fx_more;                     /* FX: strona gałek efektu (0, MORE, dalej kolejne; FX przełącza) */
    uint8_t pf_hold, pf_used, pf_latch, pf_last;   /* (v0.47) PERFORM: FX trzymany, klawisz użyty (puszczenie FX bez
                                                    * strony FX), LATCH, ostatni klawisz (nazwa na ekranie) */
    uint32_t pf_at, pf_keys, pf_lat;     /* FX wciśnięty kiedy; klawisze trzymane / zatrzaśnięte (bit = klawisz = PF_*) */
    int32_t pf_back;                     /* strona sprzed PERFORM */
    int8_t pf_mac[4];                    /* gałki: FILTER -100..100, CRUSH, THROW, DEPTH 0..100 */
    uint8_t pf_ord[PF_N], pf_n;          /* kolejność wciśnięć efektów odtwarzania (gra ostatni trzymany) */
    uint8_t pf_bank, cv_last, cv_lat, cv_step;   /* (v0.91) PERFORM: OCT = bank CURVES; krzywa ostatnia, zatrzaśnięte (bit), krok edycji */
    uint8_t pf_stay;                     /* (1.8.0, P73) PERFORM: 0 zamknięty, 1 otwarty FX (stary gest: puszczony FX zamyka), 2 został
                                          * otwarty (FX puszczony bez klawisza i gałki): do FX krótko, HOME, przycisku strony */
    uint8_t pf_selk;                     /* (2.3, C1) PERFORM: przy trzymanym SEL gałka albo klawisz — długi SEL nie przełącza ON / OFF */
    uint8_t p2_latch, p2_last, p2_mac;   /* (2.3, C6) PERFORM 2: LATCH, ostatni klawisz (nazwa, ustawienia), pokrętło makro ALGO 0..100 */
    uint32_t p2_keys;                    /* klawisze przejść trzymane */
    uint8_t p2e, p2w, p2wd;              /* (2.3, C6 edycja) edytor przejścia: klawisz + 1 (0 zamknięty); kopia robocza p2_w: klawisz + 1
                                          * (0 żadna), zmieniona (do flasha przy puszczeniu klawisza / wyjściu z edytora) */
    uint8_t p2p, p2l, p2c, p2t;          /* edytor: pozycja (0 ustawienia, 1.. ścieżki, za nimi + ADD), lista (0 brak, 1 parametry,
                                          * 2 akcje, 3 kopia na klawisz), kursor listy, pierwszy widoczny wiersz */
    uint32_t cv_held;                    /* klawisze krzywych trzymane (bit = klawisz) */
    uint8_t fxl_cur, fxl_top;            /* lista efektów (SEL trzymany): kursor 0..FX_NTYPE (miejsce w FX_ORDER, 0 EMPTY), pierwszy widoczny */
    uint8_t grp_hold, grp_done;          /* EDIT / ENV / LFO trzymany: po chwili pierwsza strona sekcji */
    uint8_t gest, gest_used, gest_src;   /* v0.35: ENV / LFO trzymany na stronie silnika albo HOME (przycisk + 1);
                                          * (v0.65) gałka = AMP ENV / LFO 1, klawisz OP = strona MOD (gest_src: GEST_*);
                                          * bez kręcenia działa przy puszczeniu */
    int8_t qback;                        /* (v0.65) strona chwilowa: powrót na tę stronę (-1: HOME) */
    uint8_t mod_src, mod_pg, mod_n, mod_btn;   /* (v0.65) strona MOD: źródło, strona celów, ile celów, jej przycisk */
    int8_t mod_back;                     /* skąd przyszliśmy (-1: HOME) */
    uint8_t sq_rg;                       /* (2.2.0, przeglądy) NOTES: siatka, przy której zaznaczono zakres (SEL + SELECT), + 1:
                                          * LOOP z zakresu przesuniętego K3 o ticki (NONE, 1/64) staje na jej liniach (bajt wyrównania) */
    uint32_t gest_at;
    int32_t glo_back;                    /* GLO: skąd przyszliśmy (drugie GLO wraca tam, na tę samą stronę) */
    uint32_t grp_at;
    uint8_t home_pend, home_used;        /* HOME na HOME: okno ENGINE przy puszczeniu, chyba że kręcono PRESETS */
    uint8_t home_hold;                   /* (v0.86) HOME trzymany na głównym ekranie: po chwili SOLO / MULTI */
    uint32_t home_at;
    uint32_t mode_until;                 /* (v0.86) do kiedy napis SOLO / MULTI po zmianie trybu (0: nie ma) */
    uint8_t mtl_cur;                     /* (v0.86) lista silników ścieżki: kursor ((3.3) karuzela: bez przewijania) */
    uint8_t scn_cur;                     /* (v0.86) lista scen: kursor */
    int32_t scn_back;                    /* lista scen: skąd przyszliśmy */
    uint32_t input_at;                   /* ostatni dotyk panelu (GLO SCREEN OFF) */
    uint8_t screen_off;
    uint8_t save_new;                    /* okno SAVE: 0 NADPISZ, 1 NOWY */
    int32_t save_back;                   /* okno SAVE: strona, na którą wracamy */
    int32_t save_id, cur;                /* okno nazwy: dokąd zapis, kursor */
    int32_t allp_back;                   /* okno ALL PRESETS: preset sprzed otwarcia (HOME wraca) */
    uint8_t allp_sel, allp_del;          /* (v1.0.2) ALL PRESETS: SEL wciśnięty (puszczony krótko = OK, trzymany = usuń USER),
                                          * okno DELETE? (SEL tak, HOME nie) */
    int32_t engp_back;                   /* okno ENGINE: silnik sprzed otwarcia (HOME wraca) */
    int32_t imp_slot, imp_back;          /* okno IMPORT: miejsce 0..31, strona do powrotu */
    uint8_t imp_cz;                      /* okno IMPORT: bank CZ (16 miejsc) zamiast DX7 */
    char name[NAME_LEN + 1];
    uint8_t scope_tail;                  /* po wybrzmieniu jeszcze kilka klatek (płaska linia) */
    uint8_t sq_pg, arp_more;             /* SEQ: strona (NOTES, PATTERN, FEEL, RACK); ARP: strona 1-3 (SELECT) */
    uint8_t sq_set, sq_rk;               /* (v0.88) ostatnia strona ustawień (PATTERN, FEEL); widok: 0 NOTES, 1 RACK */
    uint8_t rk_row, rk_top;              /* (v0.57) RACK: wybrany wiersz (dźwięk 0-15), pierwszy widoczny */
    uint16_t rk_step;                    /* RACK: ostatnio dotknięty krok (1/16 od początku wzoru) */
    uint8_t arp_hold, arp_done;          /* ARP trzymany: po chwili ustawienia (puszczony wcześniej: ON / OFF) */
    uint8_t sq_duph;                     /* (1.8.0, pkt 2C) karta nuty > DUPLICATE: 1 HERE (w tym samym miejscu), 0 NEXT STEP (bajt wyrównania) */
    uint32_t arp_at;
    int32_t arp_back;                    /* ustawienia ARP: skąd przyszliśmy */
    uint32_t sq_cur;                     /* NOTES: kursor (tick, w gridzie) */
    int32_t sq_low;                      /* NOTES: najniższa widoczna nuta */
    uint16_t sq_len;                     /* długość nowej nuty: ostatnio edytowana (0: grid) */
    int16_t sq_s1;                       /* (2.2.0, przeglądy) NOTES: zaznaczony odcinek sq_s0..sq_s1 (ticki), gdy zakres na ekranie
                                          * (sq_ra / sq_re) jest inny: szerszy przez grubszy GRID albo obcięty na brzegu wzoru po K3 (s0 == s1:
                                          * taki jak na ekranie; bajty wyrównania) */
    uint32_t sq_moved;                   /* kiedy ruszono kursor (PLAY: widok idzie za odtwarzaniem po 2 s) */
    uint8_t st_added;                    /* wpis krokowy: coś dodane (po puszczeniu kursor dalej) */
    uint8_t sq_k3v;                      /* (2.2.0) NOTES: po K3 widok i podświetlenie zostają przy przesuwanych nutach (PLAY nie przewija, jak
                                          * dawny tryb MOVE) do SELECT / SEL + SELECT / innej gałki (bajt wyrównania) */
    int16_t sq_s0;                       /* (2.2.0) początek odcinka sq_s1 (bajty wyrównania) */
    uint32_t st_mine[(SQ_NN + 31) / 32]; /* wpis krokowy: dodane w tym akordzie (nie usuwać) */
    uint8_t sqt_cur, sqt_sure;           /* okno narzędzi wzoru */
    uint8_t sqt_from;                    /* (v0.66.2) MOVE HERE FROM: ścieżka, z której nuty (gałka) */
    uint8_t sqt_src;                     /* (1.6.0, P62) COPY PATTERN / TRACK FROM: wzór, z którego (gałka) */
    int16_t sq_note;                     /* NOTES: podświetlona nuta (jedna, jak w Melodee), -1 pusty krok */
    int16_t gp_par;                      /* (glide) edycja skoków: nuta (rodzic) */
    uint8_t gp_on;                       /* (glide) NOTES: edycja skoków nuty gp_par (karta nuty > GLIDE); (1.8.0-3.1.0: 2 = tryb MOVE skoku;
                                          * (3.1.1) usunięty, przesuwa SEL + K3) */
    uint8_t gp_vib;                      /* (2.3, C5) edycja GLIDE: gałki na wibrato nuty (karta skoku > VIBRATO) */
    uint8_t sq_rng;                      /* NOTES: zaznaczony zakres (SEL + SELECT, jak w FL): edycja i karta na wszystkich */
    uint8_t gp_rng;                      /* (3.1.1) edycja GLIDE / VIBRATO: zaznaczenie SEL + SELECT (gp_rlo..gp_rhi): 0 brak, 1 kursor na
                                          * prawym końcu, 2 na lewym (bajt wyrównania) */
    uint16_t gp_mv;                      /* (3.1.1) skok / punkt przesuwany SEL + K3 (ten sam, póki w komórce kursora); bajty wyrównania */
    uint16_t gp_rlo, gp_rhi;             /* (3.1.1) zaznaczony odcinek nuty (ticki, koniec bez niego): skoki / punkty ze startem w nim */
    uint32_t sq_ra, sq_re;               /* zakres: komórka startu i końca (tick w gridzie, w obie strony) */
    uint8_t play_hold;                   /* PLAY w NOTES: krótko = od kursora, trzymany = od początku */
    uint8_t rec_hold;                    /* (v0.92) REC: krótko = nagrywanie, trzymany = strona RECORD */
    uint8_t sq_selp;                     /* (1.7.2) wysokość ostatnio podświetlonej nuty + 1 (0: jeszcze żadna; w wolnym bajcie) */
    uint8_t mv_frz;                      /* (2.2.0) NOTES: zestaw zaznaczenia zamrożony przez K3 (do zmiany zaznaczenia; 1.8.0-2.1.x: tryb MOVE) */
    uint32_t rec_at;
    uint32_t play_at;
    uint32_t play_T;                     /* (1.8.2) PLAY w NOTES: tick zegara SEQ przy naciśnięciu (zegar MIDI: start od tej chwili) */
    uint8_t sq_pitch;                   /* wysokość nowej nuty z K2 (ostatnio wpisana / zmieniona) */
    uint8_t sqn_row;                     /* karta nuty: wiersz */
    uint8_t st_on;                       /* klawisze wpisują (pusty krok albo REC) do puszczenia wszystkich */
    uint8_t sq_zv, sq_zh;                /* NOTES: zoom w pionie (SEL + K1: ile rzędów), w poziomie (SEL + K2: takty) */
    uint8_t cp_k;                        /* (v0.92) kopia dźwięku: klawisz trzymany z SEL (+ 1); (3.2.1) bez wyboru TAK / NIE */
    int8_t cp_a, cp_b, cp_back;          /* skąd, dokąd (dźwięk), strona sprzed okna */
    uint8_t redraw_roll;                 /* odtwarzanie: tylko piano roll (bez paska i chipów: mniej przesyłania) */
    uint8_t redraw;
    int8_t sq_bk, rc_bk;                 /* (2.3, R15) ustawienia SEQ: skąd weszliśmy do PATTERN / SONG (V_SEQ: sekwencer); RECORD przez REC
                                          * trzymany: strona sprzed REC (V_SEQ: rc_pg) */
    uint8_t rc_pg, rc_on;                /* (2.3, R15) strona SEQ sprzed REC; 1: wizyta z REC trzymanego (HOME wraca na rc_bk / rc_pg) */
    uint8_t oct_sel;                     /* (3.2.1, pkt 4) 1: po OCT- / OCT+ SELECT wybiera oktawę (perkusja: DRUM TUNE), póki OCT
                                          * trzymany albo widać napis OCTAVE; inny przycisk albo gałka zamyka */
} ui;                                     /* (1.8.0, miejsce) bez inicjatora: .bss zamiast .data; pola niezerowe: ui_boot() */
_Static_assert(__builtin_offsetof(__typeof__(ui), st_mine) == __builtin_offsetof(__typeof__(ui), st_added) + 4u, "ui.sq_k3v, sq_s0: RAM +0");
_Static_assert(__builtin_offsetof(__typeof__(ui), sq_moved) == __builtin_offsetof(__typeof__(ui), sq_len) + 4u, "ui.sq_s1: RAM +0");
_Static_assert(__builtin_offsetof(__typeof__(ui), gest_at) == __builtin_offsetof(__typeof__(ui), mod_back) + 4u, "ui.sq_rg: RAM +0");
static __attribute__((noinline)) void ui_redraw(void) { ui.redraw = 1; }   /* (2.2.0, miejsce) ekran od nowa (było ui.redraw = 1 w 184
                                              * miejscach) */
static __attribute__((noinline)) void knob_off(void) { ui.knob = -1; }   /* (2.2.0, miejsce) żadna kolumna gałki nie świeci */
static __attribute__((noinline)) void knob_lit(int32_t k)   /* (2.2.0, miejsce) kolumna gałki k świeci (jak przy kręceniu) */
{
    ui.knob = k;
    ui.knob_at = plat_ms();
}
#include "ogs_app_06.c"
OGS_UI void app_say(const char *a, const char *b)
{
    char t[48];
    nmx_cpy(ui.msg[0], a ? a : "", 23u);         /* (3.3.0, napisy parami) najwyżej 23 znaki jak dotąd; a / b z NMX rozkodowane; 0 =
                                                  * pusty jak dotąd (tu, nie w nmx_cpy: kompilator widzi a / b tak jak przed NMX) */
    nmx_cpy(ui.msg[1], b ? b : "", 23u);
    ui.msg_until = plat_ms() + 1300u;
    ui_redraw();
    if (ann_on()) {
        text_cpy(t, ui.msg[0]);
        if (ui.msg[1][0]) {
            text_cat2(t, " ", ui.msg[1]);
        }
        ann_say(t, 0, ANN_NOW);
    }
}
#include "ogs_app_07.c"
OGS_UI static void input(void)
{
    static uint32_t eaten;                   /* klawisze zużyte jako skróty: ich puszczenie nie gasi nuty */
    static uint8_t knote[NKEYS];             /* nuta z chwili naciśnięcia: puszczenie gasi tę samą (zmiana oktawy w
                                              * trakcie nie zostawia wiszącej nuty ani nuty w ARP); (2.2.0) bit 7: MIDI OUT już wyłączona */
    static uint8_t kch;                      /* (2.2.0, przeglądy 4; sprzed zmiany) kanał MIDI OUT z poprzedniej klatki */
    uint32_t keys, btn = plat_buttons(), k, avail = 0, shown, pr = 0, gk, kdn, kup, bdn, bup;
    int sel_shown, kvo;
    uint32_t chan = mt_ui() ? mt_ch(glob.g[G_MTFOC])   /* (v0.66.1) MULTI: MIDI OUT na kanale wybranej ścieżki (v1.0.1: z GLO) */
                  : glob.g[G_MIDICH] ? ((uint32_t)glob.g[G_MIDICH] - 1u) & 15u : 0u;   /* (2.1.0) MPE: kanał 1 */
    int32_t e;
    if (chan != kch) {                       /* (2.2.0, przeglądy 4; sprzed zmiany, fuzz przeglądu) kanał zmieniony przy trzymanym
                                              * klawiszu (MULTI: inna ścieżka — SEL + OP, silnik przez MIDI, HOME): jego nuta na MIDI OUT
                                              * gaśnie na starym kanale (było: note off przy puszczeniu szedł na nowy, a nuta wisiała) */
        for (k = 0; k < NKEYS; k++)
            if ((ui.keys & ~eaten) >> k & 1u && !(knote[k] & 0x80u)) {
                if (glob.g[G_MIDIOUT] && !sqg.arp_on)
                    plat_midi_send(0x08u | (0x80u | kch) << 8 | (uint32_t)knote[k] << 16, TO_USB);
                knote[k] |= 0x80u;
            }
        kch = (uint8_t)chan;
    }
    ko_in(btn, chan);                        /* (1.5.1) CONTROLS OUT: przyciski, MASTER */
    for (k = 0; k < NB; k++)                 /* (v1.3.0) MIDI LEARN: przyciski z kontrolera; kliknięcie = jedna klatka (kolejne: co drugą) */
        if (lr_pc[k] != lr_ps[k] && !(ui.btn >> k & 1u)) {
            lr_ps[k]++;
            if (!(ko_bm >> k & 1u))
                btn |= 1u << k;
        }
    btn |= lr_hold & ~ko_bm;
    lr_frame(btn);
    touch_poll();
    keys = touch_keys();
    kdn = keys & ~ui.keys;                   /* (2.2.0, miejsce: pamiec.md pkt 10) zbocza klawiszy i przycisków raz (ui.keys / ui.btn
                                              * zmieniają się dopiero na końcu input): naciśnięte / puszczone w tej klatce */
    kup = ui.keys & ~keys;
    bdn = btn & ~ui.btn;
    bup = ui.btn & ~btn;
    if (mt_ui() && ui.page != V_HOME && ui.page != V_ENGP && ui.page != V_MTL && ui.page != V_SCN)   /* (v0.85) poza głównym ekranem i oknami: kursor na wybranej (strony jej silnika) */
        mt_cur = (uint8_t)glob.g[G_MTFOC];
    kvo = mt_ui() && glob.g[G_MT0 + mt_cur] >= NENG;   /* (3.2.1, pkt 2) kursor na pustej ścieżce (przerwanie: ly_sync) */
    ctl.dsemi = (int8_t)(DTUNE + glob.g[G_TRANSP]);   /* (v0.56) perkusja: przestrojenie; (2.0.1) DRUM TUNE, nie oktawa klawiatury */
    if (mt_ui() && glob.g[G_MTFOC] >= 1 && glob.g[G_MTSYN] != glob.g[G_MTFOC]) {   /* (v0.66.2) SEQ w SOLO: ta ścieżka */
        glob.g[G_MTSYN] = glob.g[G_MTFOC];
        mt_gdirty = 1;
    }
    if (sq_et && (!mt_ui() || (ui.page != V_SEQ && ui.page != V_SQN && ui.page != V_SQT) || glob.g[G_MT0 + sq_et - 1] < NENG))
        sq_et = 0;                               /* (3.0.0, R16) edycja ścieżki bez silnika tylko na stronach SEQ, dopóki pusta */
    sq_drum = ENG_GRP[set.eng] == EG_DRUM;   /* (v0.57) SEQ: MUTE / SOLO wierszy, rolki rosną */
    if (ui.sq_pg == SQ_RACK && !sq_drumt()) {   /* (v0.57) silnik zmieniony na nie-perkusję: RACK -> NOTES */
        ui.sq_pg = SQ_NOTES;
        ui_redraw();
    }
    if (ui.sel_hold && ui.page >= V_HOME)
        avail = label_avail();
    gk = ui.gest ? gest_keys() : 0u;
    for (k = 0; k < NKEYS; k++) {            /* klawisz 0 to F3 (MIDI 53) */
        uint32_t bit = 1u << k, v;
        int32_t note = key_note(k);
        if (keys & bit) {                    /* nacisk: najmocniej wciśnięty klawisz */
            uint32_t q = touch_pressure(k);
            pr = q > pr ? q : pr;
        }
        if (ui.cp_k == k + 1u && !(keys & bit))   /* (v0.92) kopia dźwięku: pierwszy klawisz puszczony */
            ui.cp_k = 0;
        if (ENG_GRP[set.eng] == EG_DRUM && ui.sel_hold && (kdn & bit) && rk_row_of((uint32_t)note) >= 0
            && !(ui.page == V_SEQ && ui.sq_pg == SQ_NOTES) && !sel_keys_own()) {   /* (NOTES: SEL + klawisze = nuty w kursorze) */
            if (ui.cp_k && (keys >> (ui.cp_k - 1u) & 1u)) {   /* (v0.92, decyzja użytkownika 2026-11-04) SEL + trzymany + ten: kopia */
                eaten |= bit;
                ui.sel_used = 1;
                cp_ask(rk_row_of((uint32_t)key_note(ui.cp_k - 1u)), rk_row_of((uint32_t)note));
                continue;
            }
            ui.cp_k = (uint8_t)(k + 1u);         /* pierwszy: dalej jak zawsze (wybór dźwięku, RACK: wiersz i odsłuch) */
        }
        if (ui.sel_hold && sq_sel_trk() && (kdn & bit)
            && key_label(k) >= K_OP1 && key_label(k) <= K_OP4) {   /* (v0.90) SEL + OP1-4 w SEQ (MULTI): ścieżka T1-T4 (było SEQ + OP) */
            eaten |= bit;
            ui.sel_used = 1;
            sq_track_go(key_label(k) - K_OP1);
            continue;
        }
        if (ui.grp_hold == B_SEQ + 1u && mt_ui() && (kdn & bit)
            && key_label(k) >= K_OP1 && key_label(k) <= K_OP4) {   /* (1.6.0, K65 / P63) SEQ trzymany + OP1-4: MUTE T1-T4 (bez nuty;
                                                                    * SEQ nie otwiera już ustawień ani strony przy puszczeniu) */
            eaten |= bit;
            ui.grp_done = 1;
            mt_mute(key_label(k) - K_OP1);
            continue;
        }
        if (ui.arp_hold && mt_ui() && (kdn & bit)
            && key_label(k) >= K_OP1 && key_label(k) <= K_OP4) {   /* (1.8.0, P77) ARP trzymany + OP1-4: KEYS LAYER T1-T4 (bez nuty; ARP
                                                                    * nie przełącza się i nie otwiera ustawień) */
            eaten |= bit;
            ui.arp_done = 1;
            mt_layer(key_label(k) - K_OP1);
            continue;
        }
        if ((bit & gk) && (kdn & bit)) {   /* (v0.65) LFO / ENV trzymany + OP: strona MOD */
            eaten |= bit;
            ui.gest_src = (uint8_t)((ui.gest_src & 0xF0u) | (uint32_t)key_label(k));
            ui.gest_used = 1;
            mod_open(ui.gest_src);
            continue;
        }
        if (rk_on() && (kdn & bit) && !(bit & avail)) {   /* (v0.57) RACK */
            const int32_t w = rk_row_of((uint32_t)note);   /* biały klawisz 0-15 (perkusja: bez oktawy) */
            if (ui.pf_hold || ui.arp_hold) {     /* FX / ARP trzymany + biały klawisz: MUTE / SOLO wiersza */
                eaten |= bit;
                if (w >= 0)
                    rk_mute(w, !ui.pf_hold);
                if (ui.pf_hold)
                    ui.pf_used = 1;
                else
                    ui.arp_done = 1;
                continue;
            }
            if (!ui.sel_hold) {                  /* klawisz: krok strony; (v1.3.1, decyzja użytkownika 2026-11-06) czarny z nadrukiem:
                                                  * strona perkusji od razu (jak SEL + klawisz, koło tak samo) */
                eaten |= bit;
                if (w >= 0)
                    rk_toggle((uint32_t)w);
                else if (label_pages() & bit)
                    label_key(key_label(k));
                continue;
            }
            if (w >= 0) {                        /* SEL + klawisz: wiersz tego dźwięku; dalej gra jak zwykle (REC: nagrywa) */
                ui.rk_row = (uint8_t)w;
                rk_view();
            }
            ui.sel_used = 1;
        }
        if ((ui.pf_hold || ui.page == V_PERF) && (kdn & bit)) {   /* (v0.47) FX trzymany + klawisz: PERFORM, bez nuty; (1.8.0) na
                                                                 * ekranie PERFORM klawisze zawsze = efekty (też bez FX: otwarty, P73);
                                                                 * (3.3) SOLO i MULTI (v0.74-3.2: tylko MULTI) */
            eaten |= bit;
            if (!pf_cpu())                   /* (3.3) SOLO: łańcuch zostawia za mało mocy (PERFORM 1 i 2: CPU LIMIT, klawisz nic) */
                pf_key(k, 1);
            continue;
        }
        if (((ui.pf_keys | ui.cv_held | ui.p2_keys) & bit) && !(keys & bit))   /* puszczony klawisz PERFORM (FX już może być puszczony) */
            pf_key(k, 0);
        /* (v1.4.2, decyzja użytkownika 2026-11-07) perkusja: F#5 jak OP1-OP6 — SEL + F#5 = ENV, bez SEL gra; w RACK od razu strona
         * (label_pages wyżej). Do v1.4.1: bez SEL = ENV na każdej stronie */
        if ((bit & avail) && (kdn & bit)) {
            eaten |= bit;
            label_key(key_label(k));
            ui.sel_used = 1;
            continue;
        }
        if (ui.sel_hold && ui.page == V_SEQ && ui.sq_pg == SQ_NOTES && !ui.gp_on && (kdn & bit)) {
            eaten |= bit;                        /* NOTES: SEL trzymany + klawisz = nuta w kursorze (dodaj / usuń); (v0.90) w MULTI OP1-4: ścieżka (wyżej) */
            sq_toggle((uint32_t)note, key_vel(k));
            ui.sel_used = 1;
            continue;
        }
        if (ui.page == V_SEQ && ui.sq_pg == SQ_REC && !(sq.rec && sq.play) && (kdn & bit)) {
            eaten |= bit;                        /* (v1.1.0) RECORD: klawisz = TAP TEMPO, bez nuty (nagrywanie na żywo: gra jak zawsze) */
            rc_tap();
            continue;
        }
        if (ENG_GRP[set.eng] == EG_DRUM && !rk_on() && (kdn & bit) && !sel_keys_own()
            && (ui.sel_hold || ui.page >= V_HOME) && !kvo) {   /* perkusja: SEL trzymany + biały klawisz = wybór dźwięku bez grania;
                                                          * (v0.90, decyzja użytkownika 2026-11-03) napis też przy graniu (HOME, strony);
                                                          * (3.2.1, pkt 2) nie przy kursorze na pustej ścieżce (klawisze nie grają wybranej) */
            int32_t L = set.eng == ENG_MORPH ? mp_select(note) : set.eng == ENG_DUAL ? du_select(note) : dm_select(note);
            if (L >= 0) {
                char t[12];
                text_cpy(t, "SOUND ");           /* (2.2.0, miejsce) było char t[12] = "SOUND ": kopia wzoru bajt po bajcie (84 B) */
                int_cat(t, L + 1, 0);
                app_say(t, "SELECTED");
            }
            ui_redraw();
            if (ui.sel_hold) {
                eaten |= bit;
                ui.sel_used = 1;
                continue;
            }
        }
        if (ui.page == V_LAB && lab.pg == 2u && (kdn & bit) && !ui.sel_hold)   /* (3.1.1) LAB > SOUNDS: klawisz = dźwięk FREE / LOCK,
                                                  * gra dalej */
            lab_key(note);
        if (eaten & bit) {
            if (!(keys & bit))
                eaten &= ~bit;
            continue;
        }
        if (kdn & bit) {
            v = key_vel(k);
            knote[k] = (uint8_t)note;
            if (glob.g[G_LOCAL])                 /* GLO LOCAL OFF: klawisze tylko do MIDI (dźwięk wraca z DAW); (1.8.0) EV_KEY: KEYS LAYER */
                ev_push(EV_ON(note, v) | EV_KEY(53u + k));
            if (glob.g[G_MIDIOUT] && !sqg.arp_on)   /* z ARP na MIDI idą nuty arpeggiatora */
                plat_midi_send(0x09u | (0x90u | chan) << 8 | (uint32_t)note << 16 | v << 24, TO_USB);
        } else if (kup & bit) {
            note = knote[k] & 0x7F;
            if (glob.g[G_LOCAL])
                ev_push(EV_OFF(note));
            if (glob.g[G_MIDIOUT] && !sqg.arp_on && !(knote[k] & 0x80u))
                plat_midi_send(0x08u | (0x80u | chan) << 8 | (uint32_t)note << 16, TO_USB);
        }
    }
    sq_keys(kdn & ~eaten, kup, keys & ~eaten);   /* NOTES: wpis krokowy, zaznaczenie */
    press_keys = (float)pr / 127.0f;
    if (ui.mode_until && bdn) {  /* (v0.86) napis SOLO / MULTI: każdy przycisk (i gałka) go zamyka */
        ui.mode_until = 0;
        ui_redraw();
    }
    {                                        /* SEL: w oknach zatwierdza od razu; na stronie przy puszczeniu (MORE) */
        uint32_t bit = 1u << B_SEL;
        if (bdn & bit) {
            ui.browse = 0;
            if (ui.page == V_ALLP || ui.page == V_SCN || ui.page == V_LRN || ui.page == V_ENGP || ui.page == V_LAB) {   /* (v1.0.2) ALL PRESETS: OK przy
                                                            * puszczeniu, trzymany = usuń USER; w oknie DELETE?: tak; (v1.1.2) lista scen tak
                                                            * samo; (v1.3.0) MIDI LEARN; (1.8.0, pkt 35) okno ENGINE: OK przy puszczeniu
                                                            * (SEL trzymany + gałka: efekty zostają, fx_keep) */
                if (ui.allp_del && (ui.page == V_ALLP || ui.page == V_SCN)) {   /* (2.1.2, przegląd) DELETE? tylko w swoim oknie: okno
                                                            * IMPORT (bank z SysEx) potrafi wejść w trakcie — pierwszy SEL w LAB / MIDI LEARN
                                                            * kasował preset USER bez pytania */
                    if (ui.page == V_SCN)
                        scn_del();
                    else if (ui.allp_del == 2)   /* (2.0.2) brzmienie z banku DX7 / CZ */
                        voice_del();
                    else
                        user_del();
                } else {
                    ui.allp_del = 0;
                    ui.allp_sel = 1;
                    ui.sel_at = plat_ms();
                }
            } else if (ui.page == V_NAME) {  /* (2.3, R4; decyzja użytkownika 2026-12-10) okno nazwy: SEL = następna litera (zapis: SAVE) */
                ui.cur = step1(ui.cur, 1, NAME_LEN - 1);
                ui_redraw();
            } else if (ui.page <= V_SAVE && !PANEL_PAGE(ui.page)) {
                save_ok();
            } else if (ui.page == V_GLO) {
                glo_sel();
            } else {
                ui.sel_hold = 1;
                ui.sel_used = 0;
                ui.pf_selk = 0;
                ui.sel_at = plat_ms();
                ui_redraw();
            }
        } else if ((bup & bit) && ui.allp_sel) {
            const int ok = ui.allp_sel == 1; /* (1.8.0, pkt 35) 2: SEL + gałka (efekty zostały): puszczenie nic nie robi */
            ui.allp_sel = 0;                 /* (v1.0.2) krótko (albo trzymany na nie-USER): OK; trzymany na USER: okno DELETE? */
            if (ok && (ui.page == V_ALLP || ui.page == V_SCN || ui.page == V_LRN || ui.page == V_ENGP || ui.page == V_LAB))
                save_ok();
        } else if ((bup & bit) && ui.sel_hold) {
            ui.sel_hold = 0;
            ui.cp_k = 0;
            if (st_frz) {                        /* (1.8.0) STRETCH: po puszczeniu SEL zaznaczenie znowu = nuty w zakresie */
                st_frz = 0;
                sq_pick(0);
            }
            if (!ui.sel_used && plat_ms() - ui.sel_at < 500u)
                sel_cycle();
            knob_off();
            ui_redraw();
        }
    }
    if (ui.oct_sel && ((bdn & ~((1u << B_OCTUP) | (1u << B_OCTDN)))   /* (3.2.1, pkt 4) okno OCT: inny przycisk albo koniec napisu */
                       || (!(btn & ((1u << B_OCTUP) | (1u << B_OCTDN))) && plat_ms() >= ui.msg_until))) {
        ui.oct_sel = 0;
        ui_redraw();
    }
    for (k = 0; k < NB; k++) {
        uint32_t bit = 1u << k;
        if (!(bdn & bit) || k == B_SEL)
            continue;
        ui.browse = 0;                       /* każdy przycisk to akcja: SELECT z HOME już nie wraca sam */
        switch (k) {
        case B_OCTDN:                        /* w oknie nazwy: kursor, poza nim oktawa */
        case B_OCTUP:
            if (ui.page == V_NAME) {
                ui.cur = clamp(ui.cur + (k == B_OCTUP ? 1 : -1), 0, NAME_LEN - 1);
                ui_redraw();
            } else if (ui.page == V_PERF) {  /* (v0.91) PERFORM: bank EFFECTS / CURVES; (2.3, C6) PERFORM 2: nic */
                if (!P2_PAGE()) {
                    ui.pf_bank ^= 1u;
                    app_say("PERFORM 1", ui.pf_bank ? "CURVES" : "EFFECTS");
                }
            } else {                         /* (3.2.1, pkt 4) i okno: SELECT wybiera dalej; na końcu zakresu też napis */
                if (!octave_step(k == B_OCTUP ? 1 : -1))
                    octave_say();
                ui.oct_sel = 1;
            }
            break;
        case B_SAVE:                         /* (2.1.2, P102) SEL + SAVE na HOME / stronie silnika: LAB */
            if (ui.sel_hold && ui.page >= V_HOME && set.eng < NENG && !(mt_ui() && glob.g[G_MT0 + mt_at_cur()] >= NENG)) {
                ui.sel_used = 1;
                lab_open();
            } else {
                save_key();
            }
            break;
        case B_EDIT:
        case B_ENV:
        case B_LFO:
            if (k == B_EDIT && ui.page == V_PERF && p2e_toggle())   /* (2.3, C6) PERFORM 2: trzymany klawisz + EDIT = edytor przejścia */
                break;
            if ((ui.page >= V_HOME || ui.page == V_MOD) && !ui.sel_hold) {   /* gest; strona przy puszczeniu; (v0.86) też EDIT */
                ui.gest = (uint8_t)(k + 1u);
                ui.gest_used = 0;
                ui.gest_src = (uint8_t)((k == B_LFO ? GEST_LFO : GEST_ENV) | GEST_DEF);
                ui.gest_at = plat_ms();
                ui_redraw();
                break;
            }
            if (ui.page >= V_HOME || PANEL_PAGE(ui.page) || ui.page == V_GLO || ui.page == V_MOD) {   /* też FX, SEQ ... */
                if (PANEL_PAGE(ui.page) || ui.page == V_GLO || ui.page == V_MOD) {
                    glob_commit();
                    ui.page = V_HOME;
                }
                goto_group(k == B_EDIT ? G_EDIT : k == B_ENV ? G_ENV : G_LFO);
                ui.grp_hold = (uint8_t)(k + 1u);   /* trzymany: po chwili pierwsza strona sekcji */
                ui.grp_done = 0;
                ui.grp_at = plat_ms();
            }
            break;
        case B_HOME:
            if (ui.page == V_HOME)           /* już na HOME: okno ENGINE przy puszczeniu */
                ui.home_pend = 1;
            else
                home_key();
            ui.home_used = 0;
            ui.home_hold = ui.page == V_HOME;    /* (v0.86) dalej trzymany: SOLO / MULTI (app_frame) */
            ui.home_at = plat_ms();
            break;
        case B_GLO:                          /* GLO: wejście; drugi raz: powrót do poprzedniej sekcji i strony */
            if (ui.page >= V_HOME || PANEL_PAGE(ui.page) || ui.page == V_GLO || ui.page == V_INFO || ui.page == V_RESET
                || ui.page == V_NOTE || ui.page == V_LRN)
                go_glo();
            break;
        case B_FX:                           /* (v0.47) krótko: przy puszczeniu, trzymany: PERFORM; (3.3, Mike 2026-12-22: „jak w MULTI”)
                                              * także w SOLO (v0.74-3.2: w SOLO FX od razu); RACK: FX + klawisz = MUTE, FX przy puszczeniu */
            if (ui.page == V_FX || ui.page >= V_GLO || ui.page == V_SEQ || ui.page == V_ARP || ui.page == V_PERF) {   /* (1.8.0)
                                                                     * PERFORM, który został otwarty: FX krótko = wyjście (app_frame) */
                ui.pf_hold = 1;
                ui.pf_used = 0;
                ui.pf_at = plat_ms();
            }
            break;
        case B_SEQ:                          /* (v0.88) przy puszczeniu: go_seq; trzymany 0,7 s: seq_hold; (1.6.0) trzymany + OP1-4 w MULTI =
                                              * MUTE ścieżki (v0.66-v0.89: ścieżka, od v0.90 SEL + OP) */
            if (ui.page >= V_GLO || PANEL_PAGE(ui.page) || ui.page == V_SQT || ui.page == V_SQN || ui.page == V_SCN) {
                ui.grp_hold = (uint8_t)(k + 1u);
                ui.grp_done = 0;
                ui.grp_at = plat_ms();
            }
            break;
        case B_ARP:                          /* ARP: krótko ON / OFF (przy puszczeniu), trzymany: ustawienia */
            ui.arp_hold = 1;
            ui.arp_done = 0;
            ui.arp_at = plat_ms();
            break;
        case B_PLAY:                         /* NOTES (zatrzymany): krótko = od kursora, trzymany = od początku; (1.8.2) kursor na
                                              * początku: od razu, przy naciśnięciu (oba gesty dają to samo; było: przy puszczeniu) */
            if (!sq.play && ui.sq_cur && ((ui.page == V_SEQ && sq_roll()) || ui.page == V_SQN)) {
                ui.play_hold = 1;
                ui.play_at = plat_ms();
                ui.play_T = sq.T;
            } else {
                sq_play_key();
            }
            break;
        case B_REC:                          /* (v0.92) krótko: REC jak dotąd (przy puszczeniu), trzymany 0,4 s: strona RECORD */
            ui.rec_hold = 1;
            ui.rec_at = plat_ms();
            break;
        default: app_say("SOON", ""); break;
        }
    }
    if (ui.pf_stay == 2u && (bdn & ~(1u << B_FX)))   /* (1.8.0) otwarty PERFORM: FX + inny przycisk (SEL, OCT ...) to nie
                                                               * kliknięcie FX (puszczony nie zamyka) */
        ui.pf_used = 1;
    for (k = 0; k < NE; k++) {
        const int32_t m = (int8_t)(lr_ec[k] - lr_es[k]), s = lr_stp[k];   /* (v1.3.0) MIDI LEARN: enkodery; kroki z gałek ze stopem bez
                                                                      * przyspieszenia */
        lr_es[k] = (uint8_t)(lr_es[k] + m);
        lr_stp[k] = 0;
        if (s)
            ui.enc_at[k] = 0;
        if ((e = ko_enc((int)k) + m + s) == 0)   /* (1.5.1) ko_enc: plat_enc + obroty dla CONTROLS OUT */
            continue;
        ui.input_at = plat_ms();                 /* GLO SCREEN OFF: każdy ruch budzi */
        if (ui.pf_stay == 2u)                    /* (1.8.0) otwarty PERFORM: FX + gałka to nie kliknięcie FX */
            ui.pf_used = 1;
        if (ui.allp_del && (ui.page == V_ALLP || ui.page == V_SCN))   /* (v1.0.2) okno DELETE?: gałki stoją */
            continue;
        if (ui.mode_until) {
            ui.mode_until = 0;
            ui_redraw();
        }
        if (btn >> B_HOME & 1u)                  /* (v0.86) HOME trzymany + gałka: bez SOLO / MULTI i okna ENGINE */
            ui.home_used = 1;
        if (ui.gest)                             /* (v0.86) LFO / ENV / EDIT + gałka: puszczenie bez przejścia do sekcji */
            ui.gest_used = 1;
        if (ui.oct_sel && k != EN_SELECT) {  /* (3.2.1, pkt 4) okno OCT: inna gałka zamyka (i robi swoje) */
            ui.oct_sel = 0;
            ui_redraw();
        }
        if (k == EN_SELECT && ui.oct_sel) {  /* (3.2.1, pkt 4, Mike 2026-12-18: „po naciśnięciu oct +/- można było dodatkowo wybierać
                                              * oktawę pokrętłem select”) oktawa (perkusja: DRUM TUNE) krokiem SELECT, napis zostaje */
            if (!octave_step(e))
                octave_say();
            continue;
        }
        if (k == EN_SELECT) {                /* strony w sekcji; z HOME wszystkie */
            if (ui.page == V_HOME && mt_ui() && !ui.gest) {   /* (v0.64.2) MULTI: SELECT na HOME = ścieżka (decyzja
                                                               * użytkownika 2026-10-29; strony: EDIT / ENV / LFO) */
                mt_step(e);
                continue;
            }
            if (ui.page == V_ALLP) {         /* ALL PRESETS: SELECT po sekcjach (silnik, USER / FACTORY / FM1 ... ); (2.3) pozycje */
                int32_t id = fav_pos(), n;
                for (n = e < 0 ? -e : e; n > 0; n--)
                    id = sec_jump(id, e);
                keep_fx = (uint8_t)fx_keep();    /* (1.8.0, pkt 35) SEL trzymany: z obecnymi efektami */
                fav_go(id);
                ui_redraw();
                continue;
            }
            if (ui.page == V_FX) {
                fx_select(e);
                continue;
            }
            if (ui.page == V_SEQ) {          /* SELECT: w lewo / w prawo po krokach; (v0.89) SEL + SELECT: zaznaczenie zakresu */
                if (ui.sq_pg == SQ_RACK && ui.sel_hold) {   /* (v0.88) RACK: SEL + SELECT = kursor lewo / prawo po krokach */
                    ui.sel_used = 1;
                    ui.rk_step = (uint16_t)step1((int32_t)(ui.rk_step % rk_steps()), e, (int32_t)rk_steps() - 1);
                    ui.sq_moved = plat_ms();
                    ui_redraw();
                } else if (ui.sq_pg == SQ_RACK) {   /* (v0.57) RACK: wiersz (dźwięk) */
                    ui.rk_row = (uint8_t)step1((int32_t)ui.rk_row, e, 15);
                    rk_view();
                } else if (ap_mvl()) {       /* (1.8.0) AUTO, tryb MOVE: SELECT o GRID, SEL + SELECT o krok */
                    ap_move(e);
                } else if (gp_live()) {      /* (glide) edycja skoków: kursor po nucie; (3.1.1) SEL + SELECT: zaznaczenie (było: nic);
                                              * (3.1.1) tryb MOVE skoku (SELECT o GRID, SEL + SELECT o tick) usunięty: SEL + K3 */
                    if (ui.sel_hold)
                        ui.sel_used = 1;
                    if (!ui.sel_hold)
                        gp_cursor(e);
                    else
                        gp_range(e);
                } else if (sq_roll() && ui.sel_hold)
                    sq_range(e);
                else if (sq_roll())
                    sq_cursor((int32_t)ui.sq_cur + e * (int32_t)sq_grid());
                else                             /* (v0.88) ustawienia SEQ: strony */
                    sq_set_turn(e);
                continue;
            }
            if (ui.page == V_SQN) {          /* karta nuty: wiersz */
                ui.sqn_row = (uint8_t)clamp((int32_t)ui.sqn_row + e, 0, ui.sq_pg == SQ_AUTO ? 3 : ui.gp_on ? GP_NC - 1 : NSN - 1);   /* (1.6.0)
                                                                                                            * AUTO: 4; (glide) karta skoku: 3 */
                ui_redraw();
                continue;
            }
            if (ui.page == V_SQT) {
                ui.sqt_cur = (uint8_t)step1((int32_t)ui.sqt_cur, e, NST - 1);
                ui.sqt_sure = 0;
                ui_redraw();
                continue;
            }
            if (ui.page == V_ARP) {          /* SELECT: strona 1 / 2 / 3 (jak strony EDIT) */
                ui.arp_more = (uint8_t)step1((int32_t)ui.arp_more, e, ARP_NPG - 1);
                knob_off();
                ui_redraw();
                continue;
            }
            if (ui.page == V_FXL) {          /* lista efektów: EMPTY na górze */
                fxl_move(e);
                continue;
            }
            if (ui.page == V_MTL) {          /* (v0.86) lista silników */
                mtl_move(e);
                continue;
            }
            if (ui.page == V_LAB) {          /* (2.1.2) LAB: strony LAB / LOCKS / (FM6) DX7 */
                lab.pg = (uint8_t)step1((int32_t)lab.pg, e, lab_ns() ? 2 : 1);   /* (3.1.1) perkusja: też SOUNDS */
                knob_off();
                ui_redraw();
                continue;
            }
            if (ui.page == V_SCN) {          /* (v0.86) lista scen */
                ui.scn_cur = (uint8_t)step1((int32_t)ui.scn_cur, e, SCN_N - 1);
                ui_redraw();
                continue;
            }
            if (ui.page == V_ENGP) {         /* okno ENGINE: SELECT po kolei */
                engine_turn(e, 0);
                continue;
            }
            if (ui.page == V_MOD) {          /* (v0.65) strona MOD: strony celów */
                mod_select(e);
                continue;
            }
            if (ui.page == V_GLO) {          /* GLO: sekcja, strona sekcji, działanie SYSTEM */
                glo_select(e);
                continue;
            }
            if (ui.page == V_CPY)            /* (v0.92) kopia dźwięku; (3.2.1) SELECT nic (było TAK / NIE): SEL kopiuje, HOME anuluje */
                continue;
            if (ui.page == V_RESET) {        /* FACTORY RESET: co (przed potwierdzeniem) */
                if (!ui.reset_sure)
                    ui.reset_opt = (uint8_t)((ui.reset_opt + e % 3 + 3) % 3);
                ui_redraw();
                continue;
            }
            if (ui.page == V_INFO || ui.page == V_NOTE)
                continue;
            if (ui.page == V_LRN) {          /* (v1.3.0) MIDI LEARN: wiersz */
                if (!ui.lr_on)
                    ui.lr_cur = (uint8_t)step1((int32_t)ui.lr_cur, e, LR_N - 1);
                ui_redraw();
                continue;
            }
            if (ui.page == V_NAME) {         /* okno nazwy: (1.7.2, decyzja użytkownika 2026-11-13) SELECT = kursor (było: litera;
                                              * OCT- / OCT+ dalej też kursor), K1 = litera */
                ui.cur = step1(ui.cur, e, NAME_LEN - 1);
                ui_redraw();
                continue;
            }
            if (ui.page == V_SAVE) {         /* okno SAVE: SELECT przełącza NADPISZ / NOWY; (1.6.0) FM6: w kółko z SEND AS DX7 */
                const uint32_t nn = save_n();
                ui.save_new = (uint8_t)((ui.save_new + (e > 0 ? 1u : nn - 1u)) % nn);
                ui_redraw();
                continue;
            }
            if (ui.page == V_IMPORT) {       /* okno IMPORT: miejsce 1-8 (DX7, CZ od v0.53 też) */
                int32_t nb = ui.imp_cz ? NCZB_USE : NSYX_USE;
                ui.imp_slot = (ui.imp_slot + e % nb + nb) % nb;
                ui_redraw();
                continue;
            }
            if (ui.page == V_PERF) {         /* (2.3, C6; decyzja użytkownika 2026-11-28) PERFORM: SELECT przełącza PERFORM 1 / 2 (było:
                                              * strony sekcji, czyli wyjście z PERFORM — dalej: HOME, FX, przycisk strony); edytor
                                              * przejścia: pozycja / kursor listy */
                if (ui.p2e)
                    p2e_select(e);
                else
                    pf_page(e);
                continue;
            }
            if (ui.page == V_HOME) {
                show(G_ALL, 0);              /* z HOME zawsze od 1, w którą stronę by nie kręcić */
                ui.browse = 1;
            } else {
                uint8_t b = ui.browse;
                show(ui.grp, ui.idx + e);
                ui.browse = b;
            }
            ui.browse_until = ui.grp == G_ALL ? plat_ms() + QUICK_MS : 0u;
        } else if (k == EN_PRESET) {         /* jedyny wyjątek od SEL: HOME trzymany = poziom instrumentów */
            if (btn >> B_HOME & 1u)
                ui.home_used = 1;
            preset_turn(e, (btn >> B_HOME & 1u) != 0u);
        } else if (k == EN_ALGO) {
            if (ui.page == V_FX)             /* FX: (3.3, Mike 2026-12-22) ALGO = strony jak FX (w prawo dalej, w lewo wstecz, w kółko);
                                              * efekt do slotu tylko z listy (HOLD SEL) — było: ALGO wybierał efekt */
                fx_algo(e);
            else if (ui.page == V_FXL)       /* lista efektów: ALGO po grupach (v0.55) */
                fxl_group(e);
            else if (ui.page == V_MTL)       /* (v0.86) lista silników: ALGO po grupach */
                mtl_group(e);
            else if (ui.page == V_ENGP)      /* okno ENGINE: ALGO po grupach (VA, DIGI, DRUM) */
                engine_turn(e, 1);
            else if (ui.page == V_HOME && mt_ui() && (ui.sel_hold || glob.g[G_MT0 + mt_at_cur()] >= NENG)) {   /* (v0.85) MULTI: główny
                                                                     * ekran, silnik ścieżki; (1.5.0, decyzja użytkownika 2026-11-07)
                                                                     * SEL + ALGO, samo ALGO jak w SOLO (pusta ścieżka: samo ALGO też) */
                ui.sel_used = 1;
                mt_engine(e);
            }
            else if (ui.page == V_ALLP) {    /* ALL PRESETS: ALGO po silnikach (v0.37, jak po grupach w oknie ENGINE) */
                keep_fx = (uint8_t)fx_keep();    /* (1.8.0, pkt 35) SEL trzymany: z obecnymi efektami */
                fav_go(eng_jump(fav_pos(), e));
                ui_redraw();
            }
            else if (ui.page == V_SEQ && ui.sel_hold) {   /* SEQ: SEL trzymany + ALGO = długość wzoru; (v0.88) co beat / krok / takt: OPTIONS */
                ui.sel_used = 1;
                if (sq_roll())                   /* (v0.91, decyzja użytkownika 2026-11-03) NOTES: SEL + ALGO = długość wzoru co GRID
                                                  * (v0.90: długość nuty); RACK i ustawienia: wzór co BEAT */
                    sq_len_grid(e);
                else
                    sq_len_turn(e);
            } else if (ui.page == V_SEQ && ui.sq_pg == SQ_RACK) {   /* (v0.57) RACK: ALGO = strona kroków (po 16) */
                const int32_t np = (int32_t)(rk_steps() + 15u) / 16;
                const int32_t pg = step1((int32_t)(ui.rk_step % rk_steps()) / 16, e, np - 1);
                char t[16], n[6];
                rk_goto((uint32_t)pg);
                ui.sq_moved = plat_ms();
                int_suf(t, pg * 16 + 1, 0, "-");
                int_cat(t, pg * 16 + 16, 0);
                app_say("STEPS", t);
                ui_redraw();
            } else if (ui.page == V_SEQ && sq_roll()) {   /* NOTES (i AUTO): ALGO = GRID (jak snap w FL); (1.7.2) kolejność 1/1, 1/2,
                                                       * 1/4 ... 1/32 (numery 7, 6, 0 ... 5), w prawo drobniej; (2.2.0) dalej 1/64, NONE
                                                       * (8, 9), na NONE stoi */
                const int32_t r = step1((sqp.grid >= 8u ? (int32_t)sqp.grid : sqp.grid >= 6u ? 7 - (int32_t)sqp.grid
                                         : (int32_t)sqp.grid + 2), e, 9);
                int32_t g = r >= 8 ? r : r < 2 ? 7 - r : r - 2;
                if (g != sqp.grid) {
                    const uint32_t og = sq_grid();
                    sqp.grid = (uint8_t)g;
                    sq_changed();
                    sq_regrid(og);                   /* (2.2.0, przegląd) NOTES: nuta i zaznaczenie zostają (było: sq_cursor) */
                }
                app_say("GRID", SS(L_GRID[sqp.grid]));
            } else if (ui.page == V_PERF && P2_PAGE()) {   /* (2.3, C6) PERFORM 2: ALGO = pokrętło makro przejścia (do potwierdzenia) */
                p2_algo(e);
            } else {
                algo_turn(e);
            }
        } else {
            knob_turn(k - EN_K1, e);
        }
    }
    if (GV(G_CTLOUT))                        /* (1.5.1) CONTROLS OUT: gałki ruszone na FM1 */
        ko_knobs(chan, btn);
    if (ui.gest && !(btn >> (ui.gest - 1u) & 1u)) {   /* v0.35: puszczony LFO / ENV bez gestu: jak dotąd */
        uint32_t b = ui.gest - 1u;
        int used = ui.gest_used, lng = plat_ms() - ui.gest_at >= 400u;
        ui.gest = 0;
        ui_redraw();
        if (!used && ui.page == V_MOD) {     /* (v0.65) strona MOD: jej przycisk zamyka, drugi idzie do swojej sekcji */
            const uint32_t own = ui.mod_btn;
            mod_close();
            if (b == own)
                used = 1;
        }
        if (!used && ui.page >= V_HOME) {
            if (lng) {                       /* trzymany: pierwsza strona sekcji, bez MORE */
                show(b == B_ENV ? G_ENV : b == B_LFO ? G_LFO : G_EDIT, 0);
                ui.more_lock = 0;
            } else {
                goto_group(b == B_ENV ? G_ENV : b == B_LFO ? G_LFO : G_EDIT);
            }
        }
    }
    if ((bup >> B_HOME & 1u) && ui.home_pend) {
        ui.home_pend = 0;
        if (!ui.home_used && ui.page == V_HOME)
            engine_open();
    }
    if (ui.home_hold && (!(btn >> B_HOME & 1u) || ui.home_used)) {
        ui.home_hold = 0;
        ui_redraw();
    }
    if (keys != ui.keys || btn != ui.btn) {
        ui_redraw();
        ui.input_at = plat_ms();
    }
    ui.keys = keys;
    ui.btn = btn;
    /* skróty działają od razu, ale świecą dopiero po przytrzymaniu SEL (krótkie kliknięcie nie miga klawiszami) */
    shown = sel_lit() ? avail : 0u;
    sel_shown = shown != 0u;                 /* (v0.64.4) tryb MONO / POLY świeci tylko przy SEL, nie przy LFO / ENV */
    shown |= gk;                             /* LFO / ENV trzymany: klawisze źródeł przygaszone */
    if (ui.sel_hold && sq_sel_trk() && plat_ms() - ui.sel_at >= SEL_SHOW_MS)   /* (v0.90) SEL trzymany w SEQ (MULTI): OP1-4 = ścieżki z silnikiem */
        for (k = 0; k < MT_N; k++)
            if (glob.g[G_MT0 + k] < NENG)
                shown |= 1u << LABEL_KEY[K_OP1 + k];
    {                                            /* (2.1.2) podpowiedzi SEL / ARP od razu (naciśnięcie = nowa klatka, jak każdy przycisk); po
                                                  * 0,4 s zmienia się już tylko widok czterech VOL na HOME w MULTI (mt_vl). Do 2.1.1: podpowiedzi
                                                  * po 0,4 s (stąd tu SEL, okna ALL PRESETS / ENGINE, ARP; i nowa klatka przy zapaleniu skrótów) */
        static uint8_t selh_was;
        const uint8_t h = (uint8_t)mt_vl();
        if (h != selh_was) {
            selh_was = h;
            ui_redraw();
        }
    }
    {
        static const uint8_t LED[3] = {B_EDIT, B_ENV, B_LFO};   /* świeci przycisk sekcji tej strony */
        uint32_t lit = label_lit();
        if (ui.gest && (ui.gest_src & 0xFu) != GEST_DEF)   /* wybrane źródło gestu: pełnym */
            lit |= 1u << LABEL_KEY[ui.gest_src & 0xFu];
        if (sel_shown)                           /* SEL trzymany: też bieżący tryb */
            lit |= 1u << LABEL_KEY[pget(E->mode) ? K_POLY : K_MONO];
        if (ui.sel_hold && sq_sel_trk() && plat_ms() - ui.sel_at >= SEL_SHOW_MS)   /* (v0.90) SEL trzymany w SEQ (MULTI): wybrana ścieżka pełnym
                                                  * ((3.0.0, R16) edytowana, też bez silnika) */
            lit |= 1u << LABEL_KEY[K_OP1 + sq_utrk()];
        if (arp_lay()) {                         /* (1.8.0, P77) ARP trzymany: OP1-4 ścieżek z silnikiem (KEYS LAYER ON: pełnym); (3.2.1, pkt 1)
                                                  * warstwy ścieżki pod kursorem, ona sama pełnym (gra z klawiszy) */
            const int32_t kc = mt_at_cur();
            const uint32_t L = LY_OF(kc) | 1u << kc;
            for (k = 0; k < MT_N; k++)
                if (glob.g[G_MT0 + k] < NENG)
                    *(L >> k & 1u ? &lit : &shown) |= 1u << LABEL_KEY[K_OP1 + k];
        }
        int gl = glob.g[G_LIGHTS], kl = glob.g[G_KEYL];
        /* (3.2.1, pkt 4, Mike 2026-12-18; 2026-12-21 na FM1, trzecia uwaga: „tylko 1 oktawa niech będzie na 2gim poziomie, a wszystkie
         * pozostałe na 3cim”) diody OCT: oktawa 0 = obie ciemne; dalej przycisk kierunku: ±1 średnio, ±2 .. ±4 pełnym, bez migania; obie
         * strony tak samo. Było: (druga uwaga: „wywalmy miganie”) ±1 i ±2 średnio, ±3 i ±4 pełnym; (pierwsza) ±1 średnio, ±2 pełnym,
         * ±3 / ±4 migały co 800 / 400 ms; przed nią ±1 poświata, ±2 średnio, ±3 pełnym, ±4 co 250 ms. Perkusja (DRUM TUNE, półtony): poza
         * 0 pełnym jak dotąd */
        const int32_t ov = oct_shown(), oa = ov < 0 ? -ov : ov;
        const uint32_t ob = ov > 0 ? 1u << B_OCTUP : ov < 0 ? 1u << B_OCTDN : 0u, octb = (1u << B_OCTUP) | (1u << B_OCTDN);
        const int dro = ENG_GRP[set.eng] == EG_DRUM;
        const uint32_t olit = dro || oa >= 2 ? ob : 0u;
        const uint32_t omid = !dro && oa == 1 ? ob : 0u;
        /* (3.3, Mike 2026-12-21) przycisk strony pb pełnym (EDIT / ENV / LFO też bez MORE: „od teraz będziemy mogli to wyczytać jedynie
         * z ekranu”); LAB: SAVE (było HOME); ustawienia ARP: ARP; SEL / HOME i miganie: led_conf */
        const uint32_t pb = (ui.page == V_HOME || ui.page == V_ALLP || ui.page == V_ENGP ? 1u << B_HOME
                       : ui.page == V_GLO || ui.page == V_INFO || ui.page == V_RESET || ui.page == V_NOTE || ui.page == V_LRN ? 1u << B_GLO
                       : ui.page == V_FX || ui.page == V_FXL || ui.page == V_PERF ? 1u << B_FX
                       : ui.page == V_SCN ? 1u << B_HOME
                       : ui.page == V_SEQ || ui.page == V_SQT || ui.page == V_SQN ? 1u << B_SEQ : ui.page == V_ARP ? 1u << B_ARP
                       : ui.page == V_IMPORT ? 1u << B_SEL
                       : ui.page == V_SAVE || ui.page == V_NAME || ui.page == V_LAB ? 1u << B_SAVE
                       : ui.page == V_MOD ? 1u << ui.mod_btn
                       : ui.page <= V_SAVE ? 1u << B_HOME
                       : 1u << LED[page_group(ui.page)]), lc = led_conf(pb);
        uint32_t bl = btn
                    | olit                   /* oktawa poza 0 (perkusja: DRUM TUNE) */
                    | pb;
        uint32_t kb = (kl == 3 ? 0u : keys & ~avail) | lit | (ui.page == V_PERF ? ui.pf_keys | ui.pf_lat : 0u), kd = 0, kmid = 0;
        if (ui.pf_lat)                           /* (v0.47) zatrzaśnięty efekt PERFORM gra: FX świeci */
            bl |= 1u << B_FX;
        if (sq.play)                             /* SEQ gra: PLAY (zielony); REC: nagrywanie */
            bl |= 1u << B_PLAY;
        if (sq.rec)
            bl |= 1u << B_REC;
        if (sqg.arp_on)                          /* ARP świeci, gdy gra (klik włącza / wyłącza) */
            bl |= 1u << B_ARP;
        if (kl == 1 || kl == 2)                  /* GLO KEY LIGHTS: przygaszone C albo wszystkie białe */
            for (k = 0; k < NKEYS; k++) {
                uint32_t pc = (53u + k) % 12u;
                if (kl == 1 ? pc == 0u : (0xAB5u >> pc & 1u))
                    kd |= 1u << k;
            }
        if (sqg.a[AR_KLIGHT] && sq_scale() && ENG_GRP[set.eng] != EG_DRUM && ui.page != V_PERF
            && !(ui.page == V_SEQ && ui.sq_pg == SQ_NOTES)) {   /* (v1.2.0) ARP > KEY > LIGHTS (zamiast GLO KEY LIGHTS): klawisze
                                                                 * skali przygaszone, tonika jaśniej; RACK / NOTES / PERFORM: swoje */
            kd = 0;
            for (k = 0; k < NKEYS; k++) {
                const uint32_t pc = (uint32_t)key_note(k) % 12u;
                if (pc == sqg.a[AR_KEY])
                    kmid |= 1u << k;
                else if (sq_scale() >> pc & 1u)
                    kd |= 1u << k;
            }
        }
        if (rk_on()) {                           /* (v0.87) RACK zamiast KEY LIGHTS: krok z nutą średnio, grający pusty najciemniej,
                                                  * grający z nutą pełnym światłem */
            rk_leds();
            kb |= rk_keys(rk_led_note & rk_led_play);
            kmid = rk_keys(rk_led_note & ~rk_led_play);
            kd = rk_keys(rk_led_play & ~rk_led_note) | label_pages();   /* (v1.3.1) klawisze stron perkusji: przygaszone */
        }
        if (ui.page == V_LAB && lab.pg == 2u) {  /* (3.1.1) LAB > SOUNDS: dźwięki losowane pełnym, zostające przygaszone */
            kb |= rk_keys(lab_rows());
            kd = rk_keys(~lab_rows() & 0xFFFFu);
        }
        if (ui.page == V_SEQ && ui.sq_pg == SQ_NOTES) {   /* (v0.90) NOTES: nuty kroku pod kursorem */
            sq_leds();
            kb |= sq_led_full;
            kmid |= sq_led_mid;
            kd &= ~(sq_led_full | sq_led_mid);
        }
        bl = (bl | (lc & 0xFFFFu)) & (~(lc >> 16) | btn);   /* (3.3) led_conf: SEL / HOME pełnym; średnio (fxon niżej) SEL i półtakt
                                                          * migania (wciśnięty pełnym) */
        {                                        /* jak plat_leds: PLAY świeci i przygasa swoją zieloną diodą */
            uint32_t play = 1u << B_PLAY, db = gl ? ((1u << NB) - 1u) & ~bl : 0u;
            db &= ~octb;                         /* (3.2.1) OCT bez poświaty (0 ciemne; ±1 średnio niżej, też przy GLO LIGHTS OFF) */
            bl = (bl & ~play) | (bl & play ? LED_PLAY_GREEN : 0u);
            db = (db & ~play) | (db & play ? LED_PLAY_GREEN : 0u);
            plat_lights(bl, kb, db, kd & ~kb, gl ? gl : kd || db ? 1 : 0);
        }
        {                                        /* FX przygaszony jaśniej, gdy któryś efekt gra */
            const fx_slot_t *fc = fxc.cur[set.eng];
            uint32_t fxon = 0;
            int32_t f;
            for (f = 0; f < FX_SLOTS; f++)
                fxon |= fc[f].mode;
            if (mt_ui())                         /* (v0.85) MASTER FX, gdy ktoś wysyła */
                fxon |= mt_swant;
            fxon = fxon && ui.page != V_FX ? 1u << B_FX : 0u;
            if (ui.page == V_SEQ || ui.page == V_SQT || ui.page == V_SQN ? sqp_dirty || sqg_dirty : EDT(set.eng))
                fxon |= 1u << B_SAVE;            /* brzmienie zmienione: SAVE delikatnie (do wciśnięcia); (1.8.0) na stronach SEQ:
                                                  * wzór niezapisany (SAVE zapisuje wzór) */
            fxon |= lc >> 16 | (omid & ~btn);    /* (3.3) SEL, miganie; (3.2.1) OCT ±1: średnio */
            if (!sqg.arp_on && (ui.page == V_ARP || sqg.latch))   /* ustawienia ARP, arp wyłączony: przygaszony; (1.5.0) też LATCH
                                                                * bez ARP (nuty wiszą) */
                fxon |= 1u << B_ARP;
            plat_lights_mid(fxon, (shown & ~lit) | kmid); /* dostępne skróty przygaszone, tylko przy trzymanym SEL */
        }
    }
}
#include "ogs_app_08.c"
void app_input_only(void) { input(); }
#include "ogs_app_09.c"
static void speak(void)
{
    if (ann_on() && ann_where()) {
        char t[64], nm[24];
        text_cpy(t, "OG SYNTH ");
        text_cat2(t, E->name, ". ");
        cur_name(nm);
        text_cat(t, nm);
        ann_say(t, 0, ANN_NOW);
    }
    ann_tick(plat_ms());
}
#include "ogs_app_10.c"
void app_ui_init(void)
{
    touch_on(1);
    if (!splash_until) {                     /* pierwszy raz: logo jeszcze chwilę */
        uint32_t now = plat_ms();
        splash_until = now + splash_left();  /* (3.2.1) do 4 s od włączenia (ogs_app_10.c SPLASH_END) */
        splash_on = 1;
        ui.input_at = 0;
        cv_bgc[0] = 0;                       /* (2.0.2) logo na czarnym jak przy starcie (fm1-base: przed app_init), także z tłem motywu */
        app_splash();
        plat_led_sweep(glob.g[G_LIGHTS], splash_until - (spl_o0 = plat_ms()));   /* (3.3: logo gaśnie razem ze światłem, ogs_app_10.c)
                                              * (po app_splash: logo dekoduje się ok. 0,1 s — światło kończy się
                                              * razem z logo) (3.2.1, pkt 7, Mike 2026-12-18; 2026-12-21 na FM1: „niech animacja
                                              * trwa tyle co ekran og synth … nie usuwaj żadnej, tylko dodaj”) światło na starcie, tyle co
                                              * logo: po klawiszach od lewej, od prawej, od środka na boki, na końcu przyciski rozjaśniają się
                                              * i wracają (Felucca 1.1 + łatka felucca-bsp); koniec jak GLO LIGHTS (OFF: ciemno). Klawisz
                                              * albo przycisk kończy ją od razu (logo też) */
    } else {
        lcd_fill(0, 0, 240, 240, C_BLACK);
    }
    glob_apply();                            /* krzywe klawiszy po touch_on; (2.0.2) po logo: tło motywu od pierwszej strony */
    ui_redraw();
}
#include "ogs_app_11.c"
/* (2.3, C4, decyzja użytkownika 2026-12-06: „zmiana powinna działać natychmiastowo”) GLO > AUDIO > BUFFER na urządzeniu: wyjście
 * przygasa (out_mute, jak przed zapisem flasha), dźwięk staje, bufor bierze koniec puli efektów (nagranie SAMPLE REC przesuwa się
 * pod niego), pula od nowa (ogony efektów urwane, ścieżki MULTI od nowa — jak przy zmianie sceny), dźwięk rusza z nowym buforem;
 * SEQ dalej od tego samego miejsca. Start: bufor platformy (256), ustawienie z GLO w pierwszej klatce (cisza). Woła app_frame
 * przed out_unmute: dźwięk wraca w tej samej klatce */
OGS_UIN static void ab_step(void)
{
    const uint32_t w = AB_SET();
    int16_t *rs;
    int32_t *m;
    if (w == ab_have)
        return;
    out_mute();
    plat_audio_pause();
    m = ogs_fx_abuf(w ? 4u * (APP_BLOCK << w) : 0u, &rs);   /* dwie połowy x stereo x int32 */
    rsm_moved(rs);
    ab_have = (uint8_t)w;                    /* (3.0.0, R2) przed pulą: limity efektów (AB_FXS / AB_FXM) z nowego bufora */
    ab_k = 0;                                /* (3.0.0, R2) pierwszy app_render po resume = blok 0 przerwania */
    ab_dw = 0;
    fxl_req((1u << FXL_NU) - 1u);            /* (3.0.0, R2) inny limit: łańcuchy od nowa jak przy wczytaniu (ponad mniejszy stoją) */
    if (mt_on)
        mt_apply();
    else
        ogs_fx_arena_give();
    plat_audio_resume(APP_BLOCK << w, m);
}

OGS_UI void app_frame(void)
{
    static uint32_t last_pct, lit;
    static int32_t last_note = -2;
    static uint8_t was_dirty;
    static uint8_t stop_all;                 /* (2.3, A1 c) od PLAY / REC: po STOP brzmienie i GLO zapisują się, gdy tylko ucichnie */
    uint32_t now, pct;
    int32_t note;
    input();
#if OGS_PERF
    if (e0w.nodraw)                          /* (2.3, E0) „nie rysuj” na czas okna pomiaru: jak app_input_only */
        return;
#endif

    if (rsm.fresh && set.eng == ENG_SMP) {   /* (2.0) nowe nagranie: SAMPLE gra je (K1 = REC) — też po powrocie z innego silnika */
        rsm.fresh = 0;
        set_param(SMP_SLOT, SA_REC);
        EDT(set.eng) = (uint8_t)snap_differs(set.eng);
    }
    ap_frame();                              /* (1.6.0) AUTO: koniec dotyku gałki, SAVE po zmianach z linii */
    if (mx_lv && mt_xg <= 0.0f) {            /* (v1.4.0) do SOLO: wyjście cicho, bliźniaki do flasha, potem pula dla łańcucha */
        mx_store();
        mx_lv = 0;
        mt_ver++;
        mx_hold = 0;
    }
    mx_sync();                               /* (v1.4.0) bliźniaki: przed brzmieniami sceny */
    if (mt_rd) {                             /* (2.3, pary) ścieżki MULTI od nowa (BUFFER, RESAMPLE ...): pasek pokazuje, która gra */
        mt_rd = 0;
        ui_redraw();
    }
    sg_frame();                              /* (1.8.0, P75 / P76) SONG / kolejka wzoru (ogs_auto.c) */
    mt_scene_presets();                      /* (v0.73) scena MULTI: brzmienia po przygaszeniu */
    if (set.eng == ENG_WT)                   /* (2.0, Shrub A) L2-L4 DRAW pojawiły się / zniknęły */
        wt_pages_fix();
    vx_frame();                              /* (2.3, C7) VECTOR: piramidy pasm oscylatorów (TABLE / POSITION / import USER) */
    {                                        /* (v0.88) perkusja: inny dźwięk (też MIDI): numer, gałki i wykres strony od razu */
        static int32_t lane = -1;
        const int32_t d = drum_page_lane();
        if (d != lane) {
            lane = d;
            ui_redraw();
        }
    }
    /* czas PO wejściu: gałka zapisuje quick_at / sel_at... plat_ms() z obsługi; wzięty wcześniej now bywał o 1 ms
     * mniejszy, now - quick_at przekręcał się na ogromną liczbę i strona szybka na mgnienie wracała do HOME (v0.30) */
    now = plat_ms();
    pct = vol_pct();                         /* to samo, co na ekranie (inaczej VOL zostawał na 1 %) */
    speak();
    if (splash_on) {                         /* logo: do SPLASH_END albo pierwszego dotyku */
        if (now < splash_until && !ui.input_at) {
            app_splash_out(now);             /* (3.3) od przebiegu od środka logo gaśnie */
            return;
        }
        splash_on = 0;
        lcd_fill(0, 0, 240, 240, C_BLACK);
        ui_redraw();
        altf_say();                          /* (2.3) wybrana czcionka nazw, której nie ma w pamięci FM1: komunikat po logo */
        if (plat_restore_torn())             /* (2.3, miejsce M3) przywracanie kopii przerwane w trakcie zapisu: część presetów z kopii,
                                              * część sprzed niej — przypomnienie przy każdym starcie, aż przywracanie dojdzie do końca */
            app_say("HALF RESTORED", "RESTORE AGAIN");
    }
    {                                        /* GLO SCREEN OFF: ekran czarny po czasie bez dotyku panelu */
        uint32_t off = SCROFF_S[glob.g[G_SCROFF]] * 1000u;
        int dark = off && now - ui.input_at >= off;
        if (dark != ui.screen_off) {
            ui.screen_off = (uint8_t)dark;
#ifndef PLAT_HOST
            /* (1.6.4, skrzynka #13, odtworzone na FM1) podświetlenie zostaje włączone: zgaszone (PA2) przy małym poborze
             * prądu FM1 wyłączał głośnik, diody i klawiaturę aż do wyłączenia zasilania (procesor i USB działały dalej).
             * Teraz jedno wypełnienie na czarno, potem lcd.c nic nie rysuje (lcd_dark); po przebudzeniu cały ekran od nowa
             * (jak po logo) */
            if (dark) {
                lcd_fill(0, 0, 240, 240, C_BLACK);
                lcd_dark = 1;
            } else {
                lcd_dark = 0;
                lcd_fill(0, 0, 240, 240, C_BLACK);
            }
#endif
            ui_redraw();
        }
    }
    ab_step();                               /* (2.3, C4) GLO > AUDIO > BUFFER */
    out_unmute();                            /* zapisy flasha z poprzedniej klatki zrobione: dźwięk wraca płynnie */
    if (ui.page == V_HOME || ch_txt[0])      /* (v1.1.0) CHORD NAME na HOME */
        chord_name_upd(plat_ms());
    if (pend_preset >= 0 && (dk_quiet || !eng_sounding() || preset_eng(pend_preset) != set.eng)) {
        int32_t id = pend_preset;            /* preset czekał na przygaszenie: teraz (cisza, bez trzasku) */
        preset_go(id);
        ui_redraw();
    }
    {
        static uint32_t dk_seen;
        if (dk_done != dk_seen) {            /* przełącznik wszedł przy zerze: gwiazdka SAVE od nowa */
            dk_seen = dk_done;
            EDT(set.eng) = (uint8_t)snap_differs(set.eng);
            ui_redraw();
        }
    }
    {                                        /* Program Change: n-ty preset bieżącego silnika (0 = INIT); (2.1.0, P92) z Bankiem: silnik,
                                              * MULTI: ścieżki z kanału (pc_go) */
        int32_t q, t;
        if (pc_req >= 0 && (q = pc_take(&pc_req)) >= 0 && !mt_ui())
            pc_go(-1, q);
        if (pc_pend >= 0) {                  /* MULTI: ścieżka przełączona / nowy silnik gra — jej preset (z przygaszeniem jak z gałki) */
            if (!mt_ui() || glob.g[G_MTFOC] != pc_pt) {   /* (w międzyczasie inna ścieżka z panelu albo SOLO: preset przepada) */
                pc_pend = -1;
            } else if (*(volatile uint16_t *)&mt_seen == mt_ver && mt_ft == pc_pt && eng_ready()) {
                preset_go(pc_pend);
                pc_pend = -1;
                ui_redraw();
            }
        } else if (mt_ui() && pend_preset < 0) {   /* następna ścieżka z kolejki (po jednej; czekający preset najpierw) */
            for (t = 0; t < MT_N; t++)
                if (mt_pcq[t] >= 0) {
                    if ((q = pc_take(&mt_pcq[t])) >= 0)
                        pc_go(t, q);
                    break;
                }
        }
    }
    if (ui.allp_sel == 1 && now - ui.sel_at >= SEL_EQ_MS     /* (1.8.0, pkt 35) po SEL + gałce (2) nigdy */
        && (ui.page == V_ALLP ? IS_USER(CUR) || bank_of(CUR) >= 0 : ui.page == V_SCN && glob.scn[ui.scn_cur].ok)) {
                                             /* (v1.1.2) też scena; (2.0.2) też brzmienie z banku DX7 / CZ */
        ui.allp_sel = 0;                     /* (v1.0.2) ALL PRESETS: SEL trzymany 0,8 s na USER = okno DELETE? */
        ui.allp_del = (uint8_t)(ui.page == V_ALLP && bank_of(CUR) >= 0 ? 2 : 1);
        ui_redraw();
    }
    if (ui.allp_sel == 1 && ui.page == V_LAB && now - ui.sel_at >= SEL_EQ_MS) {   /* (2.1.2) LAB: SEL trzymany = A z powrotem */
        ui.allp_sel = 2;
        lab_go(LO_BACK);
        app_say("LAB", "BACK TO A");
    }
    dx_cl = (uint8_t)(GV(G_FMENG) != 0);  /* (2.1.2) FM ENGINE: CLASSIC (silnik i ekran FM6) */
    if (syx_ready && ui.page != V_IMPORT) {   /* (2.1.2, przegląd) okno IMPORT znikło inaczej niż HOME / SEL (strona szybka, REC, SEQ):
                                              * bank już nie czeka (jak CANCELLED) — inaczej import / kopia / dumpy odmawiałyby do wyłączenia */
        syx_ready = 0;
        cz_in_mask = 0;
    }
    if (ui.page == V_LAB && (set.eng != lab.eng || CUR != lab.a || imp_lab)) {   /* (2.1.2) silnik albo preset zmieniony (MIDI, SysEx, PRESETS),
                                                                         * (przegląd) brzmienie z SysEx: LAB zamknięty (A = brzmienie z wejścia) */
        ui.page = V_HOME;
        ui_redraw();
    }
    imp_lab = 0;
    if (lab.op && (dk_quiet || !eng_sounding()))   /* (2.1.2) LAB: zmiana przy ciszy */
        lab_do();
    if (ui.allp_sel && ui.page == V_LRN && !ui.lr_on && now - ui.sel_at >= SEL_EQ_MS) {   /* (v1.3.0) MIDI LEARN: SEL trzymany = wyczyść */
        ui.allp_sel = 0;
        lr_clear();
    }
    if (ui.page == V_FX && ui.sel_hold && !ui.sel_used
        && now - ui.sel_at >= SEL_EQ_MS) {   /* SEL trzymany: lista efektów; (v0.92, decyzja użytkownika 2026-11-04) wszędzie 0,8 s jak na EQ
                                              * (SEL + SELECT przesuwa efekt) */
        ui.sel_used = 1;
        fxl_open();
    }
    if (ui.page == V_PERF && ui.p2e && ui.sel_hold && !ui.sel_used && now - ui.sel_at >= 400u) {   /* (2.3, C6) edytor przejścia:
                                                                     * SEL trzymany 0,4 s = lista (jak lista efektów), nie ON / OFF */
        ui.sel_used = 1;
        p2e_sel(1);
    }
    if (ui.page == V_PERF && ui.sel_hold && !ui.sel_used && !ui.pf_selk && now - ui.sel_at >= SEL_EQ_MS) {   /* (2.3, C1; decyzje użytkownika
                                                                     * 2026-12-05 / 12-06) PERFORM: SEL trzymany 0,8 s bez gałki i klawisza =
                                                                     * PERFORM ON / OFF (było GLO > AUDIO > PERFORM); krótko: LATCH jak dotąd */
        ui.sel_used = 1;
        pf_onoff();
    }
    if (ui.page == V_HOME && mt_ui() && ui.sel_hold && !ui.sel_used && now - ui.sel_at >= SEL_EQ_MS) {   /* (v0.86) główny ekran MULTI: lista
                                                                     * silników; (1.5.0) po 0,8 s jak lista efektów: SEL + ALGO = silnik */
        ui.sel_used = 1;
        mtl_open();
    }
    if (ui.home_hold && ui.page == V_HOME && now - ui.home_at >= HOME_HOLD_MS) {   /* (v0.86) HOME trzymany: SOLO / MULTI */
        ui.home_hold = 0;
        ui.home_used = 1;                    /* (bez okna ENGINE przy puszczeniu) */
        mode_toggle();
    }
    if (ui.mode_until && now >= ui.mode_until) {
        ui.mode_until = 0;
        ui_redraw();
    } else if ((ui.mode_until || ui.page == V_ENGP || ui.page == V_MTL) && bt.rev && !ui.redraw
               && now - ui.scope_at >= (anim_fast() ? 16u : ui.mode_until ? 40u : 32u)) {   /* (3.3) napis SOLO / MULTI z czerni
                                              * i karuzela okna ENGINE w ruchu: klatki animacji (jak oscyloskop, który wtedy stoi; przy
                                              * CPU od 75 % napis co 40 ms, karuzela co 32 ms jak w prototypie); bt.rev 0 = cały / na
                                              * miejscu: ekran stoi */
        ui.redraw = 2u;
        ui.scope_at = now;
    }
    {                                        /* (v0.31) efekty w 16 bitach: zmiana = nowa klatka, pierwszy = komunikat 3 s */
        static uint32_t lo_seen;
        uint32_t lo = mt_ui() || *(volatile uint16_t *)&mt_seen != mt_ver ? 0u : ogs_fx_lo();   /* (v0.82) MULTI: wysyłki zawsze w 16 bitach, bez komunikatu;
                                                                                                * (v0.86) wyjście z MULTI: bez chwili ze starym układem */
        if (lo != lo_seen) {
            if (lo && !lo_seen && ui.page == V_FX)   /* (2.3, R5a) komunikat tylko z ruchu na stronie FX (dodany efekt, dłuższy DELAY);
                                              * po wczytaniu presetu, przy przeglądaniu, po zmianie BUFFER i trybu: same pomarańczowe nazwy */
                lo_note_until = (now + 3000u) | 1u;
            lo_seen = lo;
            ui_redraw();
        }
        if (lo_note_until && (int32_t)(now - lo_note_until) >= 0) {
            lo_note_until = 0;
            ui_redraw();
        }
    }
    if (ui.page == V_FX) {                   /* ostrzeżenie CPU: zmiana stanu = nowa klatka */
        static uint8_t heavy;
        uint8_t h = plat_cpu_pct() >= 80u;
        if (h != heavy) {
            heavy = h;
            ui_redraw();
        }
    }
    if (ui.rec_hold) {                       /* (v0.92) REC: puszczony przed 400 ms = nagrywanie, trzymany = RECORD (drugi raz: z powrotem) */
        int up = !(btn_now() >> B_REC & 1u);
        if (up || now - ui.rec_at >= 400u) {
            ui.rec_hold = 0;
            if (up)
                sq_rec_key();
            else if (ui.page == V_SEQ && ui.sq_pg == SQ_REC)
                sq_set_home();               /* (2.3, R15) jak HOME (było: sekwencer) */
            else
                sq_rec_open();
        }
    }
    if (ui.play_hold) {                      /* PLAY w NOTES: puszczony przed 400 ms = od kursora */
        int up = !(btn_now() >> B_PLAY & 1u);
        if (up || now - ui.play_at >= 400u) {
            ui.play_hold = 0;
            sq.from = up ? ui.sq_cur : 0u;
            sq.late = (uint16_t)(sq.ext ? sq.T - ui.play_T : 0u);   /* (1.8.2) zegar MIDI: wzór liczony od naciśnięcia (było: od
                                              * puszczenia / 0,4 s — ok. 150 ms za DAW); nuty z tej chwili grają (chase), odliczanie krótsze */
            sq_play_key();
            if (!up)
                app_say("PLAY", "FROM START");
        }
    }
    if (ui.pf_stay && ui.page != V_PERF)     /* (1.8.0) z PERFORM wyszedł przycisk strony (EDIT, GLO, SEQ, SELECT ...; też przy trzymanym FX) */
        pf_leave();
    if (ui.page == V_PERF) {                 /* (1.8.0) PERFORM nad stroną chwilową / przeglądaniem (2 s bez kręcenia): czas liczy się od
                                              * wyjścia z PERFORM (było: wracała do HOME w trakcie i zamykała PERFORM, który został) */
        ui.quick_at = now;
        ui.browse_until = now + QUICK_MS;
    }
    if (ui.pf_hold) {                        /* (v0.47) FX: trzymany 300 ms = PERFORM; krótko (puszczenie) = FX / MORE */
        if (!(btn_now() >> B_FX & 1u)) {
            ui.pf_hold = 0;
            if (ui.page == V_PERF) {
                /* (1.8.0, P73: skrzynka #15 „Loud Difficulty”, decyzje użytkownika 2026-11-13) FX trzymany i puszczony bez klawisza efektu
                 * i gałki: PERFORM zostaje otwarty (klawisze = efekty bez FX) do FX krótko (bez niczego innego), HOME albo przycisku
                 * strony; stary gest FX + klawisz / gałka: puszczony FX zamyka jak dotąd ((v0.90) klawisz efektu trzymany bez LATCH,
                 * klawisz krzywej: przy jego puszczeniu); w otwartym FX + klawisz nie zamyka */
                if (ui.pf_stay == 1u && !ui.pf_used)
                    ui.pf_stay = 2;
                else if (ui.pf_stay == 2u ? !ui.pf_used && now - ui.pf_at < 300u : !(ui.pf_latch ? 0u : ui.pf_keys) && !(ui.p2_latch ? 0u : ui.p2_keys)
                         && !ui.cv_held)
                    pf_leave();
                ui_redraw();
            } else if (!ui.pf_used)
                fx_press();
        } else if (ui.page != V_PERF && now - ui.pf_at >= 300u && !rk_on()) {   /* (v0.57) RACK: FX + klawisz = MUTE */
            pf_enter();
        }
    }
    if (ui.arp_hold) {                       /* ARP: trzymany 400 ms = ustawienia / powrót; krótko = ON / OFF */
        if (!(btn_now() >> B_ARP & 1u)) {
            ui.arp_hold = 0;
            if (ui.arp_done) {
            } else if (rk_on() && now - ui.arp_at >= 400u) {   /* (v0.57) RACK: trzymany bez klawisza = ustawienia (przy
                                                              * puszczeniu: ARP + klawisz = SOLO) */
                go_arp();
            } else {                         /* (v1.2.0, decyzja użytkownika 2026-11-06) także w ustawieniach ARP: ON / OFF (strony:
                                              * SELECT; v0.91 - v1.1.2 tam 1 <-> MORE) */
                arp_toggle();
            }
        } else if (!ui.arp_done && now - ui.arp_at >= (mt_ui() ? HOME_HOLD_MS : 400u) && !rk_on()) {   /* (1.8.0) MULTI: 0,7 s, jak SEQ
                                                                                         * (czas na ARP + OP1-4 = KEYS LAYER) */
            ui.arp_done = 1;
            if (ui.page >= V_GLO || PANEL_PAGE(ui.page) || ui.page == V_SQT || ui.page == V_SQN)
                go_arp();
        }
    }
    if (ui.grp_hold) {                       /* EDIT / ENV / LFO trzymany: pierwsza strona sekcji */
        uint32_t b = ui.grp_hold - 1u;
        if (!(btn_now() >> b & 1u)) {
            ui.grp_hold = 0;
            if (b == B_SEQ && !ui.grp_done)
                go_seq();
        } else if (!ui.grp_done && now - ui.grp_at >= (b == B_SEQ ? HOME_HOLD_MS : 400u)) {   /* (1.6.0, P63) SEQ: 0,7 s jak HOME
                                                                                         * (czas na SEQ + OP1-4 = MUTE) */
            ui.grp_done = 1;
            if (b == B_SEQ)                  /* (v0.88) ustawienia sekwencera; w MULTI w nich też sceny */
                seq_hold();
            else {
                show(b == B_EDIT ? G_EDIT : b == B_ENV ? G_ENV : G_LFO, 0);
                ui.more_lock = 0;            /* trzymany: pierwsza strona bez MORE (krótki nacisk już przełączył) */
            }
        }
    }
    if (!sq.play)                            /* (2.2.0, przegląd) widok stoi po K3 tylko w trakcie grania: K3 przy STOP, potem
                                              * PLAY (też z MIDI) — widok za głowicą jak w int-230 (było: stał do SELECT / innej gałki) */
        ui.sq_k3v = 0;
    if (ui.page == V_SEQ && sq.play) {       /* odtwarzanie: linia w piano rollu (co 1/32), widok za nią po 2 s */
        static uint32_t at;
        uint32_t p = sq.pos / 12u;
        if (p != at) {
            at = p;
            if (sq_roll() && !ui.gp_on && !ap_mv && !ui.sq_k3v && now - ui.sq_moved > 2000u && sq.pos / sq_span() != ui.sq_cur / sq_span()) {
                if (ui.sq_note >= 0)             /* (1.8.0, pkt 31) jak ruch kursora: nuta najbliższa wysokością (było: wybór znikał,
                                                  * a następny K2 wpisywał nową nutę); edycja glide, AUTO MOVE i (2.2.0) po K3 w NOTES:
                                                  * widok stoi (K3 dalej przesuwa te same nuty, jak dawny tryb MOVE) */
                    ui.sq_selp = (uint8_t)(sqp.n[ui.sq_note].note + 1u);
                ui.sq_cur = sq.pos / sq_span() * sq_span();   /* widok: takty, które grają */
                if (!ui.sq_rng)
                    ui.sq_note = sq_cell_near(ui.sq_selp);
                sq_pick(0);
                ui_redraw();
            } else if (ui.sq_pg == SQ_RACK) {   /* (v0.57) RACK: strona kroków za odtwarzaniem */
                if (sq.pos / RK_T / 16u != ui.rk_step % rk_steps() / 16u) {   /* (v0.87) od razu, bez czekania 2 s */
                    rk_goto(sq.pos / RK_T / 16u);
                    ui_redraw();
                } else {
                    ui.redraw_roll = 1;
                }
            } else if (sq_roll()) {
                static uint32_t bar;
                if (sq.pos / SQ_BAR != bar) {     /* nowy takt: pasek u góry też */
                    bar = sq.pos / SQ_BAR;
                    ui_redraw();
                } else {
                    ui.redraw_roll = 1;          /* sama linia odtwarzania: tylko roll */
                }
            } else {
                ui_redraw();
            }
        }
    }
    if (ui.page == V_ARP) {                  /* ARP: kroki na wykresie */
        static uint8_t w;
        if (ar.hist_w != w) {
            w = ar.hist_w;
            ui.redraw_roll = 1;                  /* kroki ARP: sama strona (bez paska i stopki) */
        }
    }
    (void)out_quiet();                       /* co klatkę: kiedy ostatnio coś grało */
    if (ui.page == V_FX && fx_cur()->type == FX_EQ && fx_on(fx_cur()) && !(fx_xe(fx_cur())[EQX_AN] & 1u)) {   /* (v0.92) widmo EQ: 10 / s */
        static uint32_t eq_at;
        if (now - eq_at >= (anim_fast() ? 32u : 100u)) {   /* (2.0.2) przy zapasie CPU ~31 / s (było 10 / s) */
            eq_at = now;
            anim_kick();
        }
    }
    if (ui.page == V_FX && fx_cur()->type == FX_SIDECH && fx_on(fx_cur())) {   /* (2.3, R13) SIDECHAIN: kreska cyklu 15 / s (zapas: 31) */
        static uint32_t sc_at;
        if (now - sc_at >= (anim_fast() ? 32u : 66u)) {
            sc_at = now;
            anim_kick();
        }
    }
    if (ui.page == V_FX && (fx_cur()->type == FX_COMP || fx_cur()->type == FX_MBAND)) {   /* GR meter: 15 / s */
        static uint32_t gr_at;
        if (now - gr_at >= (anim_fast() ? 32u : 66u) && ((fx_cur()->mode && fm_fabsf(ogs_fx_meter[0]) + fm_fabsf(ogs_fx_meter[1]) + fm_fabsf(ogs_fx_meter[2])
                                    + fm_fabsf(ogs_fx_meter[3]) > 0.05f) || gr_show[0] != 0.0f || gr_show[1] != 0.0f
                                    || gr_show[2] != 0.0f || gr_show[3] != 0.0f)) {
            gr_at = now;
            anim_kick();
        }
    }
    if (ui.page == V_PERF && P2_PAGE()) {    /* (2.3, C6) PERFORM 2: pasek pozycji przejścia 15 / s, gdy gra, i raz po */
        static uint32_t p2_at;
        static uint8_t p2_was;
        const int on = ogs_p2_pos >= 0.0f;
        if ((on && now - p2_at >= 66u) || (!on && p2_was)) {
            p2_at = now;
            ui_redraw();
        }
        p2_was = (uint8_t)on;
    }
    {                                        /* wykres na żywo (FILTER WAVE / PHASE): 10 / s, gdy gra, i raz po */
        static uint32_t live_at;
        static uint8_t was_live;
        int live = ui.page >= 0 && ui.page < E->npages && (E == &ENG[ENG_WT] ? wt_graph_live(ui.page) : E == &ENG[ENG_PD] && pd_graph_live(ui.page))
                   && glob.g[G_VPAGES] && eng_sounding();
        if ((live && now - live_at >= (anim_fast() ? 32u : 100u)) || (!live && was_live)) {   /* (2.0.2) ~31 / s przy zapasie */
            live_at = now;
            if (live)
                anim_kick();
            else
                ui_redraw();                   /* raz po: całe */
        }
        was_live = (uint8_t)live;
    }
    {                                        /* (v1.2.3, decyzja użytkownika 2026-11-06) wyjście z NOTES (i karty nuty): oktawa sprzed
                                              * wejścia — zmiany z K2 (sq_oct_follow) i z OCT w NOTES tylko na czas edycji; perkusja:
                                              * OCT = strój, zostaje */
        static int8_t nt_oct = -128;
        const int in = (ui.page == V_SEQ && ui.sq_pg == SQ_NOTES) || ui.page == V_SQN;
        if (in && nt_oct == -128) {
            nt_oct = set.octave;
        } else if (!in && nt_oct != -128) {
            if (ENG_GRP[set.eng] != EG_DRUM)
                octave_step(nt_oct - set.octave);
            nt_oct = -128;
        }
    }
    sq_autosave(now);
    if (ui.page == V_INFO && now - ui.knob_at >= 500u) {   /* INFO: liczby na żywo */
        ui.knob_at = now;
        ui_redraw();
    }
    if (plat_cpu_pct() > cpu_peak)
        cpu_peak = plat_cpu_pct();
#if OGS_BENCH || OGS_FRAMES
    {                                        /* (2.0) pomiar (SysEx 0x10): najdłuższa przerwa między klatkami (płynność ekranu po
                                              * kompresji czcionek), 0,1 ms; build pomiarowy (tools/ui_klatki_hw.py) */
        static uint32_t at;
        const uint32_t t = plat_ticks24(), d = (t - at) / (PLAT_TICKS_PER_US * 100u);
        if (at && d > ui_fmax)
            ui_fmax = (uint16_t)(d > 16383u ? 16383u : d);
        at = t;
    }
#endif
    note = eng_held_note();
    {                                        /* bateria / USB: stopka sama (bez czekania na dotyk) */
        static int last_bat = -2;
        int b = plat_battery();
        if (b != last_bat) {
            last_bat = b;
            ui_redraw();
        }
    }
    if (sq_hint_until && now >= sq_hint_until) {
        sq_hint_until = 0;
        ui_redraw();
    }
    if (pct != last_pct || note != last_note || (ui.msg_until && now >= ui.msg_until)) {
        last_pct = pct;
        last_note = note;
        if (now >= ui.msg_until)
            ui.msg_until = 0;
        ui_redraw();
    }
    if (ui.quick && !ui.gest && now - ui.quick_at >= QUICK_MS && ui.qback >= 0)
        show_page(ui.qback);                 /* (v0.65) strona chwilowa z gestu LFO / ENV: wraca tam, skąd */
    else if ((ui.quick && !ui.gest && now - ui.quick_at >= QUICK_MS)   /* strona szybka: wraca do HOME */
             || (ui.browse && now >= ui.browse_until))   /* SELECT z HOME bez akcji: też */
        go_home();
    if (set_dirty && !was_dirty)
        ui.dirty_at = now;
    was_dirty = set_dirty;
    if (backup_back) {
        backup_back = 0;
        go_home();
        if (plat_restore_torn())             /* (2.3, miejsce M3) przerwane w trakcie zapisu (kabel, host): stan mieszany */
            app_say("HALF RESTORED", "RESTORE AGAIN");
        else
            app_say("RESTORED", "FROM USB");
    }
    /* (1.8.0, pkt 4: „po ponownym uruchomieniu ma się otwierać ostatnio używany ...”) zapis sam także na stronach FX / SEQ / ARP /
     * PERFORM / MOD, karcie nuty i TOOLS (do 1.7.1 tylko HOME, GLO i strony silnika: wyłączenie FM1 na innej stronie gubiło zmiany);
     * dalej nie w oknach przeglądania (ALL PRESETS, ENGINE, SAVE, nazwa, listy), żeby podgląd nie został „ostatnio używanym” */
    const int work = ui.page >= V_GLO || PANEL_PAGE(ui.page) || ui.page == V_SQN || ui.page == V_SQT || ui.page == V_MOD;
    /* (2.3, A1 c; decyzja użytkownika 2026-12-06) STOP / REC OFF = zapisz wszystko, gdy ucichnie: jak wzory (sq_stop_save) także
     * brzmienie i GLO — po 1 s ciszy od razu, bez czekania 5 s od zmiany i 10 s od dotknięcia (wyłączenie tuż po STOP gubiło
     * brzmienie). Jeden raz po zatrzymaniu; dalej jak dotąd */
    if (sq.play || sq.rec)
        stop_all = 1;
    const int st_now = stop_all && !sq.play && !sq.rec;
    if (set_dirty && !backup_hold && work && out_quiet()
        && (st_now || (now - ui.dirty_at >= AUTOSAVE_MS && now - ui.input_at >= FLASH_IDLE_MS))) {
        settings_save();                     /* preset, oktawa, silnik, brzmienie: same, w ciszy (zapis flasha) */
        was_dirty = 0;
    }
    if ((mt_gdirty || ((ui.page == V_GLO || st_now) && (glob_dirty || mac_bd))) && !backup_hold && work && out_quiet()
        && (st_now || now - ui.input_at >= FLASH_IDLE_MS)) {   /* (1.8.0) też GLO i ALGO KNOB, gdy zostajesz w GLO (wcześniej: przy wyjściu z GLO) */
        if (mt_gdirty)
            glob_dirty = 1;
        mt_gdirty = 0;                       /* (v0.64) MULTI: ścieżki, głośności, MUTE — jak brzmienia, w ciszy */
        glob_commit();
    }
    if (st_now && !backup_hold && work && out_quiet())
        stop_all = 0;
    {                                        /* (2.3, A1 b) NOT SAVED na dole: przerysowanie, gdy się pojawia / znika */
        static int8_t us_shown;
        const int8_t us = (int8_t)unsaved_long();
        if (us != us_shown) {
            us_shown = us;
            ui_redraw();
        }
    }
    /* (2.3, miejsce M3) porządki zapisu: obiekt, którego ostatnia kopia leży w sektorze zapasowym, wraca do swojego sektora domowego
     * (app.h APP_STORE_HOME) — jeden obiekt na klatkę, w ciszy i po chwili bez dotyku, jak zapisy same z siebie (to też zapis flasha);
     * nic do zrobienia: kilka porównań. Wskaźniki z plat_store_view nie żyją dłużej niż obsługa jednej klatki */
    if (!set_dirty && !backup_hold && work && out_quiet() && now - ui.input_at >= FLASH_IDLE_MS)
        store_tidy_q();
    {   /* (2.0.0) silnik / preset / tryb zmienione spoza panelu (SysEx, Manager, Program Change): pełne przerysowanie. Wcześniej
         * co 40 ms rysował się tylko pas oscyloskopu z tłem NOWEGO silnika, a nagłówek, nazwa presetu i stopka zostawały po starym
         * (zdjęcie użytkownika 2026-11-19: ALPHA / RAVE STAB, pod spodem „DRUMS” i uderzenia MORPH) */
        static uint32_t drawn_sig = 0xFFFFFFFFu;
        const uint32_t now_sig = (uint32_t)set.eng | (uint32_t)CUR << 8 | (uint32_t)mt_ui() << 24;
        if (now_sig != drawn_sig) {
            drawn_sig = now_sig;
            ui_redraw();
        }
    }
    scope_mode(now);                         /* (3.3.0) oscyloskop HOME, widmo EQ, obraz IMAGER (wyspa 13) */
    if (scope_on && ui.page == V_HOME && !ui.redraw && now - ui.scope_at >= (anim_fast() ? 16u : 40u)) {   /* oscyloskop: (2.0.2) przy zapasie CPU co klatkę (~62 / s), inaczej co trzecią (~21 / s), tylko gdy gra;
                                                         * (v1.1.0) tylko HOME: przy EQ bufor dla widma, bez rysowania na FX */
        if (eng_sounding())
            ui.scope_tail = 4;
        if (ui.scope_tail) {
            ui.scope_tail--;
            draw_scope();
            ui.scope_at = now;
        }
    }
    if (ui.knob >= 0 && now - ui.knob_at < 1500u)
        lit = 1;
    else if (lit) {                          /* podświetlenie gałki gaśnie */
        lit = 0;
        ui_redraw();
    }
    if (ui.redraw) {
        anim_body = ui.redraw == 2u;         /* (2.0.2) odświeżenie animacji: bez pasków i szczeliny */
        ui.redraw = 0;
        ui.redraw_roll = 0;
        if (ui.page != V_HOME && !anim_body) {             /* (2.0.2, użytkownik 2026-11-24: oscyloskop „przechodzi przez szczelinę”, jak serduszka
                                              * Bambo) wiersze 30-31 między górnym paskiem (0-29) a stroną (od 32) rysuje tylko HOME
                                              * (oscyloskop): na innych stronach czyste, w kolorze tła stron (płótno 2 wierszy, gfx.c) */
            cv_begin(240, 2, C_BLACK);
            cv_blit(0, 30);
        }
        draw();
        anim_body = 0;
    } else if (ui.redraw_roll) {
        ui.redraw_roll = 0;
        if (ui.page == V_SEQ && sq_roll()) {
            body_begin();
            draw_notes_page();
            cv_blit(0, 32);
        } else if (ui.page == V_SEQ && ui.sq_pg == SQ_RACK) {
            draw_seq();
        } else if (ui.page == V_ARP) {
            draw_arp();
        }
    }
}
#include "ogs_app_12.c"
#ifdef PLAT_HOST
int app_expect(const char *what, int *got)
{
    if (!strcmp(what, "octave"))
        *got = oct_shown();
    else if (!strcmp(what, "page"))
        *got = ui.page;
    else if (!strcmp(what, "preset"))
        *got = CUR;
    else if (!strcmp(what, "eng"))
        *got = set.eng;
    else if (!strcmp(what, "dirty"))
        *got = set_dirty;
    else if (!strcmp(what, "held"))
        *got = eng_held_note() >= 0;
    else if (!strcmp(what, "vis"))
        *got = glob.g[G_VHOME] | glob.g[G_VPAGES] << 1;
    else if (what[0] == 'p' && what[1] >= '0' && what[1] <= '9')   /* pN: parametr N bieżącego silnika */
        *got = E->p[atoi(what + 1) % E->np];
    else
        return 0;
    return 1;
}
#endif
#include "ogs_app_13.c"
