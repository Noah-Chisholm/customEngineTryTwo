#pragma once

#include <cstddef>
#include <initializer_list>
#include <type_traits>

#pragma once

#include <cstdint>

#pragma region FlagSetEnum Macro and helpers
// ============================================================
// 1. Enumerator generation
// ============================================================

#define BITFIELD_ENTRIES_1(_1) \
        _1 = (1ULL << 0)
#define BITFIELD_ENTRIES_2(_1, _2) \
        BITFIELD_ENTRIES_1(_1), _2 = (1ULL << 1)

#define BITFIELD_ENTRIES_3(_1, _2, _3) \
        BITFIELD_ENTRIES_2(_1, _2), _3 = (1ULL << 2)

#define BITFIELD_ENTRIES_4(_1, _2, _3, _4) \
        BITFIELD_ENTRIES_3(_1, _2, _3), _4 = (1ULL << 3)

#define BITFIELD_ENTRIES_5(_1, _2, _3, _4, _5) \
        BITFIELD_ENTRIES_4(_1, _2, _3, _4), _5 = (1ULL << 4)

#define BITFIELD_ENTRIES_6(_1, _2, _3, _4, _5, _6) \
        BITFIELD_ENTRIES_5(_1, _2, _3, _4, _5), _6 = (1ULL << 5)

#define BITFIELD_ENTRIES_7(_1, _2, _3, _4, _5, _6, _7) \
        BITFIELD_ENTRIES_6(_1, _2, _3, _4, _5, _6), _7 = (1ULL << 6)

#define BITFIELD_ENTRIES_8(_1, _2, _3, _4, _5, _6, _7, _8) \
        BITFIELD_ENTRIES_7(_1, _2, _3, _4, _5, _6, _7), _8 = (1ULL << 7)

#define BITFIELD_ENTRIES_9(_1, _2, _3, _4, _5, _6, _7, _8, _9) \
        BITFIELD_ENTRIES_8(_1, _2, _3, _4, _5, _6, _7, _8), _9 = (1ULL << 8)

#define BITFIELD_ENTRIES_10(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10) \
        BITFIELD_ENTRIES_9(_1, _2, _3, _4, _5, _6, _7, _8, _9), _10 = (1ULL << 9)

#define BITFIELD_ENTRIES_11(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11) \
        BITFIELD_ENTRIES_10(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10), _11 = (1ULL << 10)

#define BITFIELD_ENTRIES_12(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12) \
        BITFIELD_ENTRIES_11(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11), _12 = (1ULL << 11)

#define BITFIELD_ENTRIES_13(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13) \
        BITFIELD_ENTRIES_12(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12), _13 = (1ULL << 12)

#define BITFIELD_ENTRIES_14(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14) \
        BITFIELD_ENTRIES_13(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13), _14 = (1ULL << 13)

#define BITFIELD_ENTRIES_15(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15) \
        BITFIELD_ENTRIES_14(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14), _15 = (1ULL << 14)

#define BITFIELD_ENTRIES_16(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16) \
        BITFIELD_ENTRIES_15(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15), _16 = (1ULL << 15)

#define BITFIELD_ENTRIES_17(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17) \
        BITFIELD_ENTRIES_16(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16), _17 = (1ULL << 16)

#define BITFIELD_ENTRIES_18(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18) \
        BITFIELD_ENTRIES_17(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17), _18 = (1ULL << 17)

#define BITFIELD_ENTRIES_19(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19) \
        BITFIELD_ENTRIES_18(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18), _19 = (1ULL << 18)

#define BITFIELD_ENTRIES_20(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20) \
        BITFIELD_ENTRIES_19(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19), _20 = (1ULL << 19)

#define BITFIELD_ENTRIES_21(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21) \
        BITFIELD_ENTRIES_20(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20), _21 = (1ULL << 20)

#define BITFIELD_ENTRIES_22(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22) \
        BITFIELD_ENTRIES_21(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21), _22 = (1ULL << 21)

#define BITFIELD_ENTRIES_23(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23) \
        BITFIELD_ENTRIES_22(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22), _23 = (1ULL << 22)

#define BITFIELD_ENTRIES_24(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24) \
        BITFIELD_ENTRIES_23(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23), _24 = (1ULL << 23)

#define BITFIELD_ENTRIES_25(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25) \
        BITFIELD_ENTRIES_24(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24), _25 = (1ULL << 24)

#define BITFIELD_ENTRIES_26(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26) \
        BITFIELD_ENTRIES_25(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25), _26 = (1ULL << 25)

#define BITFIELD_ENTRIES_27(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27) \
        BITFIELD_ENTRIES_26(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26), _27 = (1ULL << 26)

#define BITFIELD_ENTRIES_28(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28) \
        BITFIELD_ENTRIES_27(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27), _28 = (1ULL << 27)

#define BITFIELD_ENTRIES_29(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29) \
        BITFIELD_ENTRIES_28(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28), _29 = (1ULL << 28)

#define BITFIELD_ENTRIES_30(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30) \
        BITFIELD_ENTRIES_29(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29), _30 = (1ULL << 29)

#define BITFIELD_ENTRIES_31(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31) \
        BITFIELD_ENTRIES_30(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30), _31 = (1ULL << 30)

#define BITFIELD_ENTRIES_32(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32) \
        BITFIELD_ENTRIES_31(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31), _32 = (1ULL << 31)

#define BITFIELD_ENTRIES_33(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33) \
        BITFIELD_ENTRIES_32(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32), _33 = (1ULL << 32)

#define BITFIELD_ENTRIES_34(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34) \
        BITFIELD_ENTRIES_33(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33), _34 = (1ULL << 33)

#define BITFIELD_ENTRIES_35(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35) \
        BITFIELD_ENTRIES_34(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34), _35 = (1ULL << 34)

#define BITFIELD_ENTRIES_36(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36) \
        BITFIELD_ENTRIES_35(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35), _36 = (1ULL << 35)

#define BITFIELD_ENTRIES_37(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37) \
        BITFIELD_ENTRIES_36(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36), _37 = (1ULL << 36)

#define BITFIELD_ENTRIES_38(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38) \
        BITFIELD_ENTRIES_37(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37), _38 = (1ULL << 37)

#define BITFIELD_ENTRIES_39(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39) \
        BITFIELD_ENTRIES_38(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38), _39 = (1ULL << 38)

#define BITFIELD_ENTRIES_40(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40) \
        BITFIELD_ENTRIES_39(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39), _40 = (1ULL << 39)

#define BITFIELD_ENTRIES_41(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41) \
        BITFIELD_ENTRIES_40(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40), _41 = (1ULL << 40)

#define BITFIELD_ENTRIES_42(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42) \
        BITFIELD_ENTRIES_41(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41), _42 = (1ULL << 41)

#define BITFIELD_ENTRIES_43(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43) \
        BITFIELD_ENTRIES_42(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42), _43 = (1ULL << 42)

#define BITFIELD_ENTRIES_44(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44) \
        BITFIELD_ENTRIES_43(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43), _44 = (1ULL << 43)

#define BITFIELD_ENTRIES_45(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45) \
        BITFIELD_ENTRIES_44(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44), _45 = (1ULL << 44)

#define BITFIELD_ENTRIES_46(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46) \
        BITFIELD_ENTRIES_45(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45), _46 = (1ULL << 45)

#define BITFIELD_ENTRIES_47(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47) \
        BITFIELD_ENTRIES_46(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46), _47 = (1ULL << 46)

#define BITFIELD_ENTRIES_48(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48) \
        BITFIELD_ENTRIES_47(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47), _48 = (1ULL << 47)

#define BITFIELD_ENTRIES_49(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49) \
        BITFIELD_ENTRIES_48(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48), _49 = (1ULL << 48)

#define BITFIELD_ENTRIES_50(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50) \
        BITFIELD_ENTRIES_49(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49), _50 = (1ULL << 49)

#define BITFIELD_ENTRIES_51(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51) \
        BITFIELD_ENTRIES_50(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50), _51 = (1ULL << 50)

#define BITFIELD_ENTRIES_52(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52) \
        BITFIELD_ENTRIES_51(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51), _52 = (1ULL << 51)

#define BITFIELD_ENTRIES_53(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53) \
        BITFIELD_ENTRIES_52(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52), _53 = (1ULL << 52)

#define BITFIELD_ENTRIES_54(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54) \
        BITFIELD_ENTRIES_53(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53), _54 = (1ULL << 53)

#define BITFIELD_ENTRIES_55(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55) \
        BITFIELD_ENTRIES_54(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54), _55 = (1ULL << 54)

#define BITFIELD_ENTRIES_56(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56) \
        BITFIELD_ENTRIES_55(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55), _56 = (1ULL << 55)

#define BITFIELD_ENTRIES_57(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56, _57) \
        BITFIELD_ENTRIES_56(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56), _57 = (1ULL << 56)

#define BITFIELD_ENTRIES_58(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56, _57, _58) \
        BITFIELD_ENTRIES_57(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56, _57), _58 = (1ULL << 57)

#define BITFIELD_ENTRIES_59(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56, _57, _58, _59) \
        BITFIELD_ENTRIES_58(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56, _57, _58), _59 = (1ULL << 58)

#define BITFIELD_ENTRIES_60(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56, _57, _58, _59, _60) \
        BITFIELD_ENTRIES_59(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56, _57, _58, _59), _60 = (1ULL << 59)

#define BITFIELD_ENTRIES_61(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56, _57, _58, _59, _60, _61) \
        BITFIELD_ENTRIES_60(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56, _57, _58, _59, _60), _61 = (1ULL << 60)

#define BITFIELD_ENTRIES_62(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56, _57, _58, _59, _60, _61, _62) \
        BITFIELD_ENTRIES_61(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56, _57, _58, _59, _60, _61), _62 = (1ULL << 61)

#define BITFIELD_ENTRIES_63(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56, _57, _58, _59, _60, _61, _62, _63) \
        BITFIELD_ENTRIES_62(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56, _57, _58, _59, _60, _61, _62), _63 = (1ULL << 62)

#define BITFIELD_ENTRIES_64(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56, _57, _58, _59, _60, _61, _62, _63, _64) \
        BITFIELD_ENTRIES_63(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _49, _50, _51, _52, _53, _54, _55, _56, _57, _58, _59, _60, _61, _62, _63), _64 = (1ULL << 63)

// ============================================================
// 2. Enum generation template
// ============================================================

#define BITFIELD_DEFINE(name, type, ...) \
    enum class name : type { \
        __VA_ARGS__ \
    };


// ============================================================
// 3. Individual bitfield implementations
// ============================================================

// 8-bit enums

#define BITFIELD_1(name, ...) \
    BITFIELD_DEFINE(name, std::uint8_t, BITFIELD_ENTRIES_1(__VA_ARGS__))

#define BITFIELD_2(name, ...) \
    BITFIELD_DEFINE(name, std::uint8_t, BITFIELD_ENTRIES_2(__VA_ARGS__))

#define BITFIELD_3(name, ...) \
    BITFIELD_DEFINE(name, std::uint8_t, BITFIELD_ENTRIES_3(__VA_ARGS__))

#define BITFIELD_4(name, ...) \
    BITFIELD_DEFINE(name, std::uint8_t, BITFIELD_ENTRIES_4(__VA_ARGS__))

#define BITFIELD_5(name, ...) \
    BITFIELD_DEFINE(name, std::uint8_t, BITFIELD_ENTRIES_5(__VA_ARGS__))

#define BITFIELD_6(name, ...) \
    BITFIELD_DEFINE(name, std::uint8_t, BITFIELD_ENTRIES_6(__VA_ARGS__))

#define BITFIELD_7(name, ...) \
    BITFIELD_DEFINE(name, std::uint8_t, BITFIELD_ENTRIES_7(__VA_ARGS__))

#define BITFIELD_8(name, ...) \
    BITFIELD_DEFINE(name, std::uint8_t, BITFIELD_ENTRIES_8(__VA_ARGS__))


// 16-bit enums

#define BITFIELD_9(name, ...) \
    BITFIELD_DEFINE(name, std::uint16_t, BITFIELD_ENTRIES_9(__VA_ARGS__))

#define BITFIELD_10(name, ...) \
    BITFIELD_DEFINE(name, std::uint16_t, BITFIELD_ENTRIES_10(__VA_ARGS__))

#define BITFIELD_11(name, ...) \
    BITFIELD_DEFINE(name, std::uint16_t, BITFIELD_ENTRIES_11(__VA_ARGS__))

#define BITFIELD_12(name, ...) \
    BITFIELD_DEFINE(name, std::uint16_t, BITFIELD_ENTRIES_12(__VA_ARGS__))

#define BITFIELD_13(name, ...) \
    BITFIELD_DEFINE(name, std::uint16_t, BITFIELD_ENTRIES_13(__VA_ARGS__))

#define BITFIELD_14(name, ...) \
    BITFIELD_DEFINE(name, std::uint16_t, BITFIELD_ENTRIES_14(__VA_ARGS__))

#define BITFIELD_15(name, ...) \
    BITFIELD_DEFINE(name, std::uint16_t, BITFIELD_ENTRIES_15(__VA_ARGS__))

#define BITFIELD_16(name, ...) \
    BITFIELD_DEFINE(name, std::uint16_t, BITFIELD_ENTRIES_16(__VA_ARGS__))

// 32-bit enums

#define BITFIELD_17(name, ...) \
        BITFIELD_DEFINE(name, std::uint32_t, BITFIELD_ENTRIES_17(__VA_ARGS__))

#define BITFIELD_18(name, ...) \
        BITFIELD_DEFINE(name, std::uint32_t, BITFIELD_ENTRIES_18(__VA_ARGS__))

#define BITFIELD_19(name, ...) \
        BITFIELD_DEFINE(name, std::uint32_t, BITFIELD_ENTRIES_19(__VA_ARGS__))

#define BITFIELD_20(name, ...) \
        BITFIELD_DEFINE(name, std::uint32_t, BITFIELD_ENTRIES_20(__VA_ARGS__))

#define BITFIELD_21(name, ...) \
        BITFIELD_DEFINE(name, std::uint32_t, BITFIELD_ENTRIES_21(__VA_ARGS__))

#define BITFIELD_22(name, ...) \
        BITFIELD_DEFINE(name, std::uint32_t, BITFIELD_ENTRIES_22(__VA_ARGS__))

#define BITFIELD_23(name, ...) \
        BITFIELD_DEFINE(name, std::uint32_t, BITFIELD_ENTRIES_23(__VA_ARGS__))

#define BITFIELD_24(name, ...) \
        BITFIELD_DEFINE(name, std::uint32_t, BITFIELD_ENTRIES_24(__VA_ARGS__))

#define BITFIELD_25(name, ...) \
        BITFIELD_DEFINE(name, std::uint32_t, BITFIELD_ENTRIES_25(__VA_ARGS__))

#define BITFIELD_26(name, ...) \
        BITFIELD_DEFINE(name, std::uint32_t, BITFIELD_ENTRIES_26(__VA_ARGS__))

#define BITFIELD_27(name, ...) \
        BITFIELD_DEFINE(name, std::uint32_t, BITFIELD_ENTRIES_27(__VA_ARGS__))

#define BITFIELD_28(name, ...) \
        BITFIELD_DEFINE(name, std::uint32_t, BITFIELD_ENTRIES_28(__VA_ARGS__))

#define BITFIELD_29(name, ...) \
        BITFIELD_DEFINE(name, std::uint32_t, BITFIELD_ENTRIES_29(__VA_ARGS__))

#define BITFIELD_30(name, ...) \
        BITFIELD_DEFINE(name, std::uint32_t, BITFIELD_ENTRIES_30(__VA_ARGS__))

#define BITFIELD_31(name, ...) \
        BITFIELD_DEFINE(name, std::uint32_t, BITFIELD_ENTRIES_31(__VA_ARGS__))

#define BITFIELD_32(name, ...) \
        BITFIELD_DEFINE(name, std::uint32_t, BITFIELD_ENTRIES_32(__VA_ARGS__))

// 64-bit enums
#define BITFIELD_33(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_33(__VA_ARGS__))

#define BITFIELD_34(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_34(__VA_ARGS__))

#define BITFIELD_35(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_35(__VA_ARGS__))

#define BITFIELD_36(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_36(__VA_ARGS__))

#define BITFIELD_37(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_37(__VA_ARGS__))

#define BITFIELD_38(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_38(__VA_ARGS__))

#define BITFIELD_39(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_39(__VA_ARGS__))

#define BITFIELD_40(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_40(__VA_ARGS__))

#define BITFIELD_41(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_41(__VA_ARGS__))

#define BITFIELD_42(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_42(__VA_ARGS__))

#define BITFIELD_43(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_43(__VA_ARGS__))

#define BITFIELD_44(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_44(__VA_ARGS__))

#define BITFIELD_45(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_45(__VA_ARGS__))

#define BITFIELD_46(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_46(__VA_ARGS__))

#define BITFIELD_47(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_47(__VA_ARGS__))

#define BITFIELD_48(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_48(__VA_ARGS__))

#define BITFIELD_49(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_49(__VA_ARGS__))

#define BITFIELD_50(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_50(__VA_ARGS__))

#define BITFIELD_51(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_51(__VA_ARGS__))

#define BITFIELD_52(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_52(__VA_ARGS__))

#define BITFIELD_53(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_53(__VA_ARGS__))

#define BITFIELD_54(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_54(__VA_ARGS__))

#define BITFIELD_55(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_55(__VA_ARGS__))

#define BITFIELD_56(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_56(__VA_ARGS__))

#define BITFIELD_57(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_57(__VA_ARGS__))

#define BITFIELD_58(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_58(__VA_ARGS__))

#define BITFIELD_59(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_59(__VA_ARGS__))

#define BITFIELD_60(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_60(__VA_ARGS__))

#define BITFIELD_61(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_61(__VA_ARGS__))

#define BITFIELD_62(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_62(__VA_ARGS__))

#define BITFIELD_63(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_63(__VA_ARGS__))

#define BITFIELD_64(name, ...) \
        BITFIELD_DEFINE(name, std::uint64_t, BITFIELD_ENTRIES_64(__VA_ARGS__))

// ============================================================
// 4. Argument-count selection and public interface
// ============================================================

#define BITFIELD_SELECT( \
    _1, _2, _3, _4, \
    _5, _6, _7, _8, \
    _9, _10, _11, _12, \
    _13, _14, _15, _16, \
    _17, _18, _19, _20, \
    _21, _22, _23, _24, \
    _25, _26, _27, _28, \
    _29, _30, _31, _32, \
    _33, _34, _35, _36, \
    _37, _38, _39, _40, \
    _41, _42, _43, _44, \
    _45, _46, _47, _48, \
    _49, _50, _51, _52, \
    _53, _54, _55, _56, \
    _57, _58, _59, _60, \
    _61, _62, _63, _64, \
    SELECTED, ...) SELECTED

#define FlagSetEnum(name, ...) \
        BITFIELD_SELECT( \
                __VA_ARGS__, \
                BITFIELD_64, BITFIELD_63, BITFIELD_62, BITFIELD_61, \
                BITFIELD_60, BITFIELD_59, BITFIELD_58, BITFIELD_57, \
                BITFIELD_56, BITFIELD_55, BITFIELD_54, BITFIELD_53, \
                BITFIELD_52, BITFIELD_51, BITFIELD_50, BITFIELD_49, \
                BITFIELD_48, BITFIELD_47, BITFIELD_46, BITFIELD_45, \
                BITFIELD_44, BITFIELD_43, BITFIELD_42, BITFIELD_41, \
                BITFIELD_40, BITFIELD_39, BITFIELD_38, BITFIELD_37, \
                BITFIELD_36, BITFIELD_35, BITFIELD_34, BITFIELD_33, \
                BITFIELD_32, BITFIELD_31, BITFIELD_30, BITFIELD_29, \
                BITFIELD_28, BITFIELD_27, BITFIELD_26, BITFIELD_25, \
                BITFIELD_24, BITFIELD_23, BITFIELD_22, BITFIELD_21, \
                BITFIELD_20, BITFIELD_19, BITFIELD_18, BITFIELD_17, \
                BITFIELD_16, BITFIELD_15, BITFIELD_14, BITFIELD_13, \
                BITFIELD_12, BITFIELD_11, BITFIELD_10, BITFIELD_9, \
                BITFIELD_8, BITFIELD_7, BITFIELD_6, BITFIELD_5, \
                BITFIELD_4, BITFIELD_3, BITFIELD_2, BITFIELD_1 \
        )(name, __VA_ARGS__)
#pragma endregion FlagSetEnum Macro and helpersjjkljiftyhjk

namespace Core {
    template <typename TEnum>
    class FlagSet {
        static_assert(std::is_enum_v<TEnum>, "TEnum must be an enum type");

    public:
        using BaseType = std::underlying_type_t<TEnum>;

        constexpr FlagSet() = default;

        constexpr FlagSet(std::initializer_list<TEnum> flags) {
            addFlags(flags);
        }

        constexpr FlagSet(TEnum flag) {
            addFlag(flag);
        }

        static constexpr BaseType getNumericValue(TEnum value) {
            return static_cast<BaseType>(value);
        }

        constexpr BaseType getRawValue() const {
            return bits;
        }

        constexpr void setRawValue(BaseType value) {
            bits = value;
        }

        constexpr bool hasFlag(TEnum flag) const {
            return (bits & getNumericValue(flag)) != 0;
        }

        constexpr bool hasFlagsOr(std::initializer_list<TEnum> flags) const {
            for (TEnum flag : flags) {
                if (hasFlag(flag)) {
                    return true;
                }
            }

            return false;
        }

        constexpr bool hasFlagsAnd(std::initializer_list<TEnum> flags) const {
            for (TEnum flag : flags) {
                if (!hasFlag(flag)) {
                    return false;
                }
            }

            return true;
        }

        constexpr bool hasExactlyOneFlagOf(std::initializer_list<TEnum> flags) const {
            std::size_t count = 0;

            for (TEnum flag : flags) {
                if (hasFlag(flag)) {
                    ++count;
                }
            }

            return count == 1;
        }

        constexpr bool hasOnlyFlagsFrom(std::initializer_list<TEnum> flags) const {
            BaseType allowedMask = 0;

            for (TEnum flag : flags) {
                allowedMask |= getNumericValue(flag);
            }

            const BaseType outsideMask = static_cast<BaseType>(~allowedMask);

            return (bits & outsideMask) == 0;
        }

        constexpr void addFlag(TEnum flag) {
            bits |= getNumericValue(flag);
        }

        constexpr void addFlags(std::initializer_list<TEnum> flags) {
            for (TEnum flag : flags) {
                addFlag(flag);
            }
        }

        constexpr void removeFlag(TEnum flag) {
            bits &= static_cast<BaseType>(~getNumericValue(flag));
        }

        constexpr void removeFlags(std::initializer_list<TEnum> flags) {
            for (TEnum flag : flags) {
                removeFlag(flag);
            }
        }

        constexpr void toggleFlag(TEnum flag) {
            bits ^= getNumericValue(flag);
        }

        constexpr void toggleFlags(std::initializer_list<TEnum> flags) {
            for (TEnum flag : flags) {
                toggleFlag(flag);
            }
        }

        constexpr void clear() {
            bits = 0;
        }

    private:
        BaseType bits = 0;
    };
}