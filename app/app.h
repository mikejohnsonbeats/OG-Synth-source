/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 Charles Vestal; OGS changes Copyright (C) 2026 Mike Johnson Beats */
/* OGS: firmware dla M-VAVE FM1 na fm1-base.
 * This header is the app's half of the contract with the platform (device/unity.c, host/plat_host.c). */
#pragma once
#include <stdint.h>
#include "plat.h"

#define APP_NAME "OG SYNTH"
#define APP_INSTALL_AT "OGSYNTH.CC/INSTALL"   /* (3.1.0) ekran „THE INSTALL IS NOT COMPLETE” (fm1-base safe_main): gdzie zainstalować
                                              * jeszcze raz; warianty z własną stroną — swój adres albo bez */
#define OGS_VERSION "3.3.0"   /* GLO > SYSTEM > INFO; (2026-12-21, Mike: „wypuścimy wtedy wszystko jako wersję 3.3”) 3.2.1 nie wychodzi osobno */
/* (2.1.2, miejsce −160 B) czułość klawiszy (fm1-base lib/touch.c, touch_config) liczy krzywą tą samą wspólną kopią fm_exp2f z ogs_fx.c
 * (-O2, app.c ogs_m_*) zamiast drugiej, wklejonej — ta sama funkcja, ta sama arytmetyka */
float ogs_m_exp2f(float x);
#define TOUCH_EXP2F ogs_m_exp2f
#define APP_SPLASH_RGB RGB(255, 154, 31)       /* #FF9A1F, pomarańczowy OG Deck */
#define APP_SPLASH                       /* ekran startowy: logo OG Synth (app_splash, app.c) */
#define APP_SPLASH_STEP                  /* (3.2.1) logo z czerni przy włączeniu: krok jasności (app_splash_step, ogs_app_10.c) */
void app_splash_step(uint32_t left);     /* left: ms do app_ui_init (~0u: jeszcze wczytywanie; 0: pełna jasność od razu) */
#define APP_BLOCK 256u                   /* frames per audio block: 5.8 ms at 44.1 kHz */
#define FM1B_UAC_RING_POOL 1             /* (3.1.0) USB AUDIO (GLO > AUDIO): pierścień ratunkowy, stan i bufor pakietu w pool (RAM pełny) */
#define APP_CANVAS_PX (240u * 182u)      /* strony i okna: 182 wiersze (bez podpowiedzi w dolnym pasku poza HOME) */
#define APP_TOUCH                        /* velocity and pressure from the keys (lib/touch.h) */
#ifndef OGS_PERF                         /* (2.3, E0) build pomiarowy: liczniki układu, zadania drugiego rdzenia, kalibracja, próba
                                          * dodatkowego RAM-u (SysEx 0x48, tools/perf_test.py; app/ogs_e0.c, fm1-base device/perf.c);
                                          * w wydaniu 0 (kod jak bez niego), 1 na gałęzi e0-pomiar */
#define OGS_PERF 0
#endif
#if OGS_PERF
#define APP_PERF                         /* (platforma: device/perf.c, plat_perf_*) */
#endif
#ifdef PLAT_HOST
#define APP_HOST_CPU2                    /* (E7-2) drugi rdzeń symulatora w aplikacji: zadanie od razu (jak dotąd) albo w testach najpóźniej
                                          * (przy czekaniu), żeby błąd kolejności rdzeni wyszedł w symulatorze, nie dopiero na FM1 */
#endif
#define APP_CRAM 7                       /* (3.0.0, E1, R5b) 7 z 8 dróg pamięci podręcznej danych jako RAM przy każdym starcie (28 KiB,
                                          * plat_cram; zmierzone na FM1 2026-12-11: przy 4 / 6 / 7 drogach moc i czekanie na dane bez
                                          * zmian wobec 0 dróg, ciężkie granie bez złego słowa, zapis flasha z tej pamięci 8 / 8 dobrze —
                                          * tools/pomiary/2026-12-11-r5b-fm1): oscyloskop, UNDO, tło HOME i bufor SysEx wychodzą z puli
                                          * (26 560 B), bufor audio BUFFER 512 / 1024 nie zabiera efektom (cr_init, ogs_fx.c ARENA_F);
                                          * w buildzie pomiarowym platforma go nie daje */


/* the store: the app's objects, the panel calibration (the platform's) and Bluetooth's address and pairing among
 * them, and their flash offsets */
/* OGS: OBJ_GLOBAL = ustawienia GLO, OBJ_USER0..7 = presety USER po 16 (01-16 .. 113-128), OBJ_FACT = nadpisane fabryczne, OBJ_SYX = spis banków DX7 (dane banków: obszar danych 0xA0000, plat_data) */
/* OBJ_FXP = efekty globalne: bieżące każdego silnika, presetów USER i nadpisanych fabrycznych (v0.9) */
enum { OBJ_SETTINGS, OBJ_PANEL, OBJ_BLE, OBJ_GLOBAL, OBJ_USER0, OBJ_USER1, OBJ_FACT, OBJ_USER2, OBJ_USER3, OBJ_SYX, OBJ_FXP,
       OBJ_FXP2, OBJ_FXX, OBJ_USER4, OBJ_USER5, OBJ_USER6, OBJ_USER7, OBJ_FXH, OBJ_FXH2, OBJ_SET2, OBJ_XTRA, OBJ_MTX, OBJ_MAC, OBJ_MSTR,
       OBJ_NOBJ };   /* (2.0) OBJ_MSTR: MASTER scen MULTI (app.c mst_scn_put) */
                                              /* OBJ_FXP2: dalsza część efektów (6 slotów nie mieści się w jednym);
                                               * OBJ_FXX: gałki efektów ponad 8 (v0.14: COMPRESSOR, MULTIBAND);
                                               * v0.16: OBJ_USER4..7 = USER 65-128, OBJ_FXH(2) = ich efekty;
                                               * v0.38: OBJ_SET2 = brzmienia na start silników 9-16, OBJ_XTRA = dodatki
                                               * presetów poza silnikiem (CHORD ...) — oba w oknie XDATA1 (0xF8000,
                                               * 0xFA000; łatka fm1-base unity.c: zapis obiektów także tam) */
#define APP_STORE_MAP {0xFC000u, 0xDC000u, 0xDE000u, 0xDA000u, 0xD4000u, 0xD6000u, 0xD8000u, 0xD0000u, 0xD2000u, 0xCE000u, 0xCC000u, 0xCA000u, \
                       0xC8000u, 0xC6000u, 0xC4000u, 0xC2000u, 0xC0000u, 0x9E000u, 0x9C000u, 0xF8000u, 0xFA000u, \
                       0x97000u, 0x99000u, 0xDE000u}   /* (2.0) OBJ_MSTR: para sektorów OBJ_BLE (Bluetooth w tym buildzie nie ma: fm1.toml
                                    * bez ble; obiekt BLE nigdzie nie czytany; (2.3, opcja 1) sektor 0xDE000 = wyspa 6, MSTR w 0xDF000) — jedyne wolne 8 KiB obszaru danych; (1.5.0) OBJ_MAC: ALGO KNOB miejsca 2-8, 0x99000-0x9AFFF; (banki DX7: 0xA0000-0xBFFFF); (v1.4.0) OBJ_MTX: bliźniaki MULTI, 0x97000-0x98FFF (wolne miejsce
                                    * banków CZ 9-16) */
/* (2.3, miejsce M3: docs/funkcje/pamiec.md) sektor domowy + wspólne zapasowe (łatka fm1-base device/storage.c). Obiekt z domem
 * (0 = kopia A pary, 1 = kopia B) trzyma na stałe JEDEN sektor swojej pary; 2 = zwykła para A/B jak dotąd. Z domem: presety USER
 * (8 obiektów), nadpisane fabryczne, spis banków DX7, (opcja 1: Mike 2026-12-10) efekty USER 65-128 (FXH, FXH2), kalibracja panelu
 * i MASTER scen, (3.1.0, USB AUDIO: Mike 2026-12-12 „Tak, nowa wyspa”) bliźniaki MULTI (MTX, dom A 0x97000) i ALGO KNOB (MAC, dom B
 * 0x9A000) — zapisywane rzadko, (3.2.0: Mike 2026-12-14 „Tak, nowa wyspa 8”) brzmienia startowe silników 9-16 (SET2, dom A
 * 0xF8000) i dodatki presetów (XTRA, dom B 0xFB000) w oknie XDATA1 — zapisywane z ustawieniami, przez sektor zapasowy i z powrotem
 * do domu (porządki w ciszy); ich drugie połówki to 9 wysp zasobów po 8 KiB (0xC1000, 0xC5000, 0xCF000, 0xD3000, 0xD7000,
 * 0x9D000, 0xDD000, 0x98000, 0xF9000), (3.2.0: Mike 2026-12-15 „USER 3 i sample krótsze”, potem „Wyspa 10 w USER 3”, potem
 * wyspa 11 na LFO / ENV -> efekty) dziesiąta, jedenasta i dwunasta, wyspy 9 (0xBE000), 10 (0xBC000) i 11 (0xBA000), to koniec
 * miejsca USER 3 (ogs_wt.c WTU_ISL, WTU_ISL0, WTU_ISL1; bez obiektu); (3.2.0, DRAW 16 i FILTER DRIVE: Mike 2026-12-16
 * „Sektory zapasowe”) trzynasta, wyspa 12 (0xC9000), to połówka B pary FXX i połówka A pary FXP2 — dwa z czterech dawnych
 * sektorów zapasowych (dom FXP2 = B, 0xCB000: loader przenosi tam kopię przed wgraniem wyspy); (3.3.0: Mike 2026-12-21 „Reszta
 * USER WAVE 3”) czternasta, wyspa 13 (0xB8000), to reszta miejsca USER 3 (ogs_wt.c WTU_ISL2; bez obiektu: miejsca już nie ma);
 * razem 112 KiB danych i kodu tylko do odczytu, wgrywa je loader z paczki firmware: fm1.toml resources.
 * Pary MTX i MAC zaczynają się od nieparzystych sektorów: loader liczy dom z miejsca sektora w wyspie, nie s ^ 0x1000. Efekty (FXP,
 * FXP2, FXX) i GLO zapisują się często: dom FXP, FXX i GLO = A, FXP2 = B (wyspa 12); połówki B FXP i GLO to wspólne sektory
 * zapasowe (APP_STORE_SPARE; do wyspy 12 cztery: także 0xC9000 i 0xCB000), z których na chwilę korzystają pozostałe; po zapisie obiekt wraca do domu (plat_store_tidy: w ciszy, przy starcie, przed aktualizacją), więc
 * starszy firmware — zna tylko pary — zawsze znajduje ostatni zapis. Te same tablice ma test tools/st_host/st_cfg.h
 * (tools/v230_store_test.mjs sprawdza zgodność) i loader (felucca-bsp loader/ldr_core.c LDR_ISL: adresy wysp). */
#define APP_STORE_HOME {2, 0, 2, 0, 1, 0, 1, 1, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 1, 0, 1, 1}
#define APP_STORE_SPARE {0xCD000u, 0xDB000u}
/* (2.3, miejsce M3) zasoby tylko do odczytu na wyspach (ogs_app_05.c res_*; fm1.toml resources): platforma pyta przed app_init,
 * czy są i czy są tej wersji; gdy nie — nie startuje aplikacji (ekran „THE INSTALL IS NOT COMPLETE”, USB działa: ponowna
 * instalacja z WGRAJ je wgrywa) */
#define APP_RES_OK
uint32_t app_res_ok(void);               /* 0: wysp nie ma albo nie są tej wersji; 1: są; (2.3, miejsce M4) ponad 1: są i jest na nich
                                          * kod — adres we flashu, gdzie kończy się ostatnia wyspa z kodem (platforma dopiero
                                          * wtedy wpuszcza tam licznik programu; docs/funkcje/pamiec.md) */

/* the contract: the platform calls these */
void app_init(void);                     /* boot: the engine, then the saved settings (or defaults) */
void app_render(int32_t *lr, uint32_t n, uint32_t master_q12);   /* audio interrupt: n stereo frames, 24-bit */
void app_panic(void);                    /* silence now (before an update rewrites the flash) */
void app_ui_init(void);                  /* the first screen, after the splash */
void app_frame(void);                    /* the UI: input and a redraw, about 60 times a second */
void app_input_only(void);               /* between frames: input only */
void app_say(const char *a, const char *b);   /* a short message on the screen and to a screen reader */

/* OGS: SysEx z USB (główna pętla): pojedyncze brzmienie DX7, bank DX7 (z OG SYNTH MANAGER w kawałkach albo w całości) */
#define APP_SYSEX
int app_sysex(const uint8_t *p, uint32_t n);
/* (2.1.2, P100) bufor syx_in na długi SysEx (bank DX7 w jednej ramce z USB) i dumpy Yamaha / Casio z gniazda TRS — fm1-base pożycza
 * go z przerwania (felucca-bsp FELUCCA_SX_BIG, device/midi_uart.c); NULL: zajęty; app_sx_big(NULL): przerwany, wraca */
#define APP_SX_BIG
uint8_t *app_sx_big(uint32_t *cap);

/* OGS: kopia zapasowa przez USB (fm1.toml backup = true; OG Synth Manager > BACKUP, tools/fm1_backup.py --magic OGS1):
 * ustawienia, brzmienia na start, presety USER, nadpisane fabryczne, spis banków DX7; (2.0.2) dane z obszaru danych (banki DX7
 * i CZ, wzory SEQ z AUTO, tablice USER WAVE i sample) dopisuje do pliku strona BACKUP (sekcja OGSD: app.c bk_sysex,
 * app/web/backup_extras.js) */
#define APP_BACKUP_OBJS {OBJ_SETTINGS, OBJ_GLOBAL, OBJ_USER0, OBJ_USER1, OBJ_FACT, OBJ_USER2, OBJ_USER3, OBJ_SYX, OBJ_FXP, OBJ_FXP2, OBJ_FXX, \
                         OBJ_USER4, OBJ_USER5, OBJ_USER6, OBJ_USER7, OBJ_FXH, OBJ_FXH2, OBJ_SET2, OBJ_XTRA, OBJ_MTX, OBJ_MAC, OBJ_MSTR}   /* (2.0)
                                          * + MASTER scen: kopie 22 obiekty */
/* (v0.38: dwa obiekty więcej na końcu; starsza kopia (17 obiektów) wczytuje się dalej — brakujące obiekty puste,
 * łatka fm1-base backup.c; kopii z nowej wersji starszy OG Synth nie przyjmie) */
#define APP_BACKUP_MAGIC 0x3153474Fu       /* "OGS1" */
#define APP_BACKUP_VERSION 1
#define APP_BACKUP_WHAT "REPLACES ALL PRESETS"
int app_backup_playing(void);
void app_backup_flush(void);
void app_backup_hold(int on);
void app_backup_restored(void);

/* OGS (v0.20): render powyżej 90 % czasu bloku (FM1) -> app_overload: silnik płynnie wycisza najstarszy wybrzmiewający
 * głos zamiast przeciążać procesor (przeciążenie = trzeszczenie) */
#define APP_OVERLOAD
void app_overload(void);

/* the host simulator's checks (host/plat_host.c "expect"): octave, wave, note (-1 none), dirty, turnsN */
#define APP_HOST_EXPECT
int app_expect(const char *what, int *got);
