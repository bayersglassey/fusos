
#define FUS_ASSERT(COND) { \
    bool _cond = (COND); \
    if(!_cond){ \
        fprintf(stderr, "Assertion failed: " #COND "\n"); \
        return 1; \
    } \
}

#define FUS_ASSERT_UINT_EQ(A, B) { \
    unsigned int _a = (A); \
    unsigned int _b = (B); \
    if(_a != _b){ \
        fprintf(stderr, "Assertion failed: " #A " == " #B "\n"); \
        fprintf(stderr, "  --> %u != %u\n", _a, _b); \
        return 1; \
    } \
}

#define FUS_ASSERT_UINT_NE(A, B) { \
    unsigned int _a = (A); \
    unsigned int _b = (B); \
    if(_a == _b){ \
        fprintf(stderr, "Assertion failed: " #A " != " #B "\n"); \
        fprintf(stderr, "  --> %u == %u\n", _a, _b); \
        return 1; \
    } \
}

