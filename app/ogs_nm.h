/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 Mike Johnson Beats */
/* OGS (3.3.0, miejsce: docs/funkcje/pamiec.md „nazwy parami”): nazwy parametrów i napisy list (tablice .pdsrc) zakodowane parami
 * bajtów w buildzie FM1 (tools/name_pack.py). Bajt 0x80 + i = para pairs[2i], pairs[2i + 1] (znak albo znów kod), reszta zwykłe
 * znaki; napis bez bajtu >= 0x80 jest zwykły. Bez zależności: app/ogs_engine.h (nm_dec, FM1) i test CI tools/v330/nm_dec_test.c. */
#pragma once
#include <stdint.h>

#define NM_NS 8u                                 /* sloty rozkodowanych nazw (pierścień): wskaźnik z PD_NAME / SS ważny przez 7 kolejnych */
#define NM_SL 16u                                /* slot: nazwa do 15 znaków i zero (name_pack.py: dłuższa zostaje zwykła) */
#define NM_ST 16u                                /* stos dekodera (name_pack.py: głębszy kod zostaje zwykły) */
#define OGS_NM_RES (NM_NS * NM_SL + 2u * NM_NS + 2u)   /* ogs_fx.c ogs_nm_res (pula, FM1): teksty, źródła (16 bit), numer slotu */
#define NM_SRC (NM_NS * NM_SL)                   /* ogs_nm_res: źródła slotów (przesunięcie od _ogs_str0, 16 bit) */
#define NM_IX (NM_SRC + 2u * NM_NS)              /* ogs_nm_res: numer następnego slotu */

static inline int nm_plain(const uint8_t *p)    /* 1: napis bez kodów (zwykły) */
{
    while (*p && *p < 0x80u)
        p++;
    return !*p;
}
/* rozkodowanie p do t: najwyżej m znaków i zero; długość. (3.3.0, napisy parami) m: slot nazwy NM_SL - 1 (nm_unpack), kopia
 * nmx_cpy (ogs_engine.h) — tyle, ile kopia zwykłego napisu. Kod z name_pack.py mieści się w stosie (sprawdzone w buildzie i w CI) —
 * granica stosu tylko na wypadek zepsutego obrazu: wtedy napis ucięty */
static inline uint32_t nm_unpackn(const uint8_t *pairs, const uint8_t *p, uint8_t *t, uint32_t m)
{
    uint8_t st[NM_ST];
    uint32_t n = 0, s = 0, c;
    while (n < m) {
        if (s)
            c = st[--s];
        else if (!(c = *p++))
            break;
        if (c < 0x80u) {
            t[n++] = (uint8_t)c;
        } else if (s <= NM_ST - 2u) {
            c = 2u * (c - 0x80u);
            st[s++] = pairs[c + 1u];
            st[s++] = pairs[c];
        } else {
            break;
        }
    }
    t[n] = 0;
    return n;
}
static inline uint32_t nm_unpack(const uint8_t *pairs, const uint8_t *p, uint8_t *t)   /* do slotu nazwy (NM_SL B) */
{
    return nm_unpackn(pairs, p, t, NM_SL - 1u);
}
