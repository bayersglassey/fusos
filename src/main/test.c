
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdbool.h>

#include "../includes.h"
#include "test.h"

fus_vm_t _vm;

static void print_tabs(fus_index_t depth){
    for(fus_index_t i = 0; i < depth; i++)printf("  ");
}

static void _fus_value_debug_print(fus_vm_t *vm, fus_value_t value,
    fus_index_t depth, bool print_own_tabs
){
    if(print_own_tabs)print_tabs(depth);
    fus_basetype_t basetype = fus_value_get_basetype(vm, value);
    switch(basetype){
    case FUS_BASETYPE_INT: {
        fus_int_t i = fus_value_to_int(vm, value);
        printf("%i\n", i);
        break;
    } case FUS_BASETYPE_STR: {
        fus_box_t *box = fus_value_get_box(vm, value);
        const char *s = fus_boxed_str_get_s(vm, box);
        printf("\"%s\"\n", s);
        break;
    } case FUS_BASETYPE_SYM: {
        fus_sym_t *sym = fus_value_get_sym(vm, value);
        fus_box_t *boxed_str = fus_sym_get_boxed_str(vm, sym);
        const char *s = fus_boxed_str_get_s(vm, boxed_str);
        char c = s[0];
        if(c == '_' || c >= 'a' && c <= 'z' || c >= 'A' && c <= 'Z'){
            printf("`%s\n", s);
        } else printf("` %s\n", s);
        break;
    } case FUS_BASETYPE_ARR: {
        fus_box_t *box = fus_value_get_box(vm, value);
        fus_len_t len;
        fus_value_t *data = fus_boxed_arr_get_data(vm, box, &len);
        printf("arr:\n");
        for(fus_index_t i = 0; i < len; i++){
            _fus_value_debug_print(vm, data[i], depth+1, true);
        }
        break;
    } case FUS_BASETYPE_OBJ: {
        fus_box_t *box = fus_value_get_box(vm, value);
        fus_box_t *boxed_keys = fus_boxed_obj_get_boxed_keys(vm, box);
        fus_box_t *boxed_vals = fus_boxed_obj_get_boxed_vals(vm, box);
        fus_len_t len;
        fus_value_t *keys_data = fus_boxed_arr_get_data(vm, boxed_keys, &len);
        fus_value_t *vals_data = fus_boxed_arr_get_data(vm, boxed_vals, &len);
        printf("obj:\n");
        for(fus_index_t i = 0; i < len; i++){
            fus_sym_t *key = fus_value_get_sym(vm, keys_data[i]);
            fus_box_t *boxed_str = fus_sym_get_boxed_str(vm, key);
            const char *key_s = fus_boxed_str_get_s(vm, boxed_str);
            print_tabs(depth+1);
            printf("%s: ", key_s);
            _fus_value_debug_print(vm, vals_data[i], depth+1, false);
        }
        break;
    } default:
        if(value == FUS_VALUE_ERR)printf("err\n");
        else if(value == FUS_VALUE_NULL)printf("null\n");
        else if(value == FUS_VALUE_T)printf("T\n");
        else if(value == FUS_VALUE_F)printf("F\n");
        else printf("Unknown basetype: %u\n", basetype);
        break;
    }
}

static void fus_value_debug_print(fus_vm_t *vm, fus_value_t value){
    _fus_value_debug_print(vm, value, 0, true);
}

typedef int test_t(fus_vm_t *vm);

static int test_ints(fus_vm_t *vm){
    printf("--=TEST INTS=--\n");

    printf("    int min/max: %i/%i\n", INT_MIN, INT_MAX);
    printf("fus int min/max: %i/%i\n", FUS_INT_MIN, FUS_INT_MAX);
    fus_value_t value = fus_value_from_int(vm, 0);
    printf("          value: %u\n", value);
    int i = fus_value_to_int(vm, value);
    printf("              i: %i\n", i);

    printf("OK\n");
    return 0;
}

static int test_strs(fus_vm_t *vm){
    printf("--=TEST STRS=--\n");

    const char *s = "Hallo!";
    printf("s: %s\n", s);
    fus_len_t s_len = fus_strlen(vm, s);
    printf("s_len: %u\n", s_len);
    fus_index_t box_i = fus_str_create(vm, s);
    printf("box_i: %u\n", box_i);
    fus_box_t *box = fus_box_get(vm, box_i);
    printf("elems_len: %u\n", box->u.arr.elems_len);
    printf("data_len: %u\n", box->u.arr.data_len);
    char *box_s = fus_boxed_str_get_s(vm, box);
    printf("box_s: %s\n", box_s);
    FUS_ASSERT(fus_strneq(vm, s, box_s, s_len))

    FUS_ASSERT_UINT_EQ(box->refcount, 1)
    //FUS_ASSERT_UINT_EQ(box->clone_i, FUS_INDEX_NONE)
    fus_box_detach(vm, box);
    FUS_ASSERT_UINT_EQ(box->refcount, 0)
    //FUS_ASSERT_UINT_NE(box->clone_i, FUS_INDEX_NONE)
    /* etc... */

    printf("OK\n");
    return 0;
}

static int test_syms(fus_vm_t *vm){
    printf("--=TEST SYMS=--\n");

    fus_value_t x = fus_sym_get_or_create_as_value(vm, "x");
    fus_value_t y = fus_sym_get_or_create_as_value(vm, "y");
    fus_value_t x_alt = fus_sym_get_or_create_as_value(vm, "x");
    printf("x: %u\n", x);
    printf("y: %u\n", y);
    printf("x_alt: %u\n", x_alt);
    FUS_ASSERT_UINT_NE(x, y)
    FUS_ASSERT_UINT_EQ(x, x_alt)

    printf("OK\n");
    return 0;
}

static int test_arrs(fus_vm_t *vm){
    printf("--=TEST ARRS=--\n");

    fus_value_t *data;
    fus_index_t box_i = fus_arr_alloc(vm, 4, &data);
    printf("box_i: %u\n", box_i);
    fus_box_t *box = fus_box_get(vm, box_i);
    printf("elems_len: %u\n", box->u.arr.elems_len);
    printf("data_len: %u\n", box->u.arr.data_len);

    fus_value_t x = fus_sym_get_or_create_as_value(vm, "x");
    fus_index_t str_i = fus_str_create(vm, "Chello.");
    data[0] = fus_value_from_int(vm, 10);
    data[1] = fus_value_from_bool(vm, true);
    data[2] = fus_value_from_sym_i(vm, x);
    data[3] = fus_value_from_box_i(vm, str_i);

    fus_value_debug_print(vm, fus_value_from_box_i(vm, box_i));

    /* str_box: test that when arr is cleaned up, the str which it was
    referencing is also detached */
    fus_box_t *str_box = fus_box_get(vm, str_i);
    FUS_ASSERT_UINT_EQ(box->refcount, 1)
    FUS_ASSERT_UINT_EQ(str_box->refcount, 1)
    fus_box_detach(vm, box);
    FUS_ASSERT_UINT_EQ(box->refcount, 0)
    FUS_ASSERT_UINT_EQ(str_box->refcount, 0)

    printf("OK\n");
    return 0;
}

static int test_objs(fus_vm_t *vm){
    printf("--=TEST OBJS=--\n");

    fus_value_t x = fus_sym_get_or_create_as_value(vm, "x");
    fus_value_t y = fus_sym_get_or_create_as_value(vm, "y");
    fus_value_t x_val = fus_value_from_int(vm, 10);
    fus_value_t y_val = fus_value_from_int(vm, 20);

    fus_value_t *keys_data;
    fus_index_t keys_i = fus_arr_alloc(vm, 2, &keys_data);
    keys_data[0] = x;
    keys_data[1] = y;

    fus_value_t *vals_data;
    fus_index_t vals_i = fus_arr_alloc(vm, 2, &vals_data);
    vals_data[0] = x_val;
    vals_data[1] = y_val;

    fus_index_t box_i = fus_obj_create(vm, keys_i, vals_i);
    printf("box_i: %u\n", box_i);
    fus_box_t *box = fus_box_get(vm, box_i);
    fus_value_debug_print(vm, fus_value_from_box_i(vm, box_i));

    fus_value_t get_x_value = fus_boxed_obj_get(vm, box, x);
    FUS_ASSERT_UINT_EQ(get_x_value, x_val);

    fus_value_t get_y_value = fus_boxed_obj_get(vm, box, y);
    FUS_ASSERT_UINT_EQ(get_y_value, y_val);

    printf("OK\n");
    return 0;
}


int main(int n_args, char* args[]){
    printf("Program start!\n");
    fus_vm_t *vm = &_vm;
    fus_vm_init(vm);

    /* For debugging purposes, useful for vm's memory to be zeroed
    instead of uninitialized.
    We don't do this in fus_vm_init because we're avoiding the standard
    library, plus it would be slow if vm is large. */
    printf("Size of VM: %zuM\n", sizeof(*vm)/1024/1024);
    memset(vm, 0, sizeof(*vm));

    test_t *tests[] = {
        &test_ints,
        &test_strs,
        &test_syms,
        &test_arrs,
        &test_objs,
        NULL
    };

    int status = 0;
    for(int i = 0; tests[i] != NULL; i++){
        test_t *test = tests[i];
        status = (*test)(vm);
        if(status != 0)break;
    }

    printf("Program end! %s\n", status == 0? "OK": "* * * FAILED * * *");
    return status;
}
