
#include "includes.h"



/*********
 * VALUE *
 *********/

fus_value_t fus_value_get(fus_vm_t *vm, fus_index_t i){
    return vm->values[i];
}

fus_value_t *fus_value_get_ptr(fus_vm_t *vm, fus_index_t i){
    return &vm->values[i];
}

fus_index_t fus_value_to_sym_i(fus_vm_t *vm, fus_value_t value){
    return value == FUS_VALUE_ERR? FUS_INDEX_NONE:
        FUS_VALUE_TO_SYM_I(value);
}

fus_index_t fus_value_to_box_i(fus_vm_t *vm, fus_value_t value){
    return value == FUS_VALUE_ERR? FUS_INDEX_NONE:
        FUS_VALUE_TO_BOX_I(value);
}

fus_int_t fus_value_to_int(fus_vm_t *vm, fus_value_t value){
    return FUS_VALUE_TO_INT(value);
}

fus_bool_t fus_value_to_bool(fus_vm_t *vm, fus_value_t value){
    return value == FUS_VALUE_T;
}

fus_value_t fus_value_from_sym_i(fus_vm_t *vm, fus_index_t sym_i){
    return sym_i == FUS_INDEX_NONE? FUS_VALUE_ERR:
        FUS_VALUE_FROM_SYM_I(sym_i);
}

fus_value_t fus_value_from_box_i(fus_vm_t *vm, fus_index_t box_i){
    return box_i == FUS_INDEX_NONE? FUS_VALUE_ERR:
        FUS_VALUE_FROM_BOX_I(box_i);
}

fus_value_t fus_value_from_int(fus_vm_t *vm, fus_int_t i){
    return FUS_VALUE_FROM_INT(i);
}

fus_value_t fus_value_from_bool(fus_vm_t *vm, fus_bool_t b){
    return b? FUS_VALUE_T: FUS_VALUE_F;
}

fus_box_t *fus_value_get_box(fus_vm_t *vm, fus_value_t value){
    fus_index_t box_i = fus_value_to_box_i(vm, value);
    return fus_box_get(vm, box_i);
}

fus_sym_t *fus_value_get_sym(fus_vm_t *vm, fus_value_t value){
    fus_index_t sym_i = fus_value_to_sym_i(vm, value);
    return fus_sym_get(vm, sym_i);
}

fus_basetype_t fus_value_get_basetype(fus_vm_t *vm, fus_value_t value){
    if(value <= FUS_VALUE_ERR)return FUS_BASETYPE_ERR;
    if(value <= FUS_VALUE_NULL)return FUS_BASETYPE_NULL;
    if(value <= FUS_VALUE_F)return FUS_BASETYPE_BOOL;
    if(value < FUS_VALUE_BOX)return FUS_BASETYPE_SYM;
    if(value < FUS_VALUE_INT){
        fus_box_t *box = fus_value_get_box(vm, value);
        return box->basetype;
    }
    return FUS_BASETYPE_INT;
}

fus_bool_t fus_basetype_is_boxed(fus_vm_t *vm, fus_basetype_t basetype){
    return FUS_BASETYPE_IS_BOXED(basetype);
}

void fus_value_detach(fus_vm_t *vm, fus_value_t value){
    fus_basetype_t basetype = fus_value_get_basetype(vm, value);
    if(fus_basetype_is_boxed(vm, basetype)){
        fus_box_t *box = fus_value_get_box(vm, value);
        fus_box_detach(vm, box);
    }
}

void fus_value_attach(fus_vm_t *vm, fus_value_t value){
    fus_basetype_t basetype = fus_value_get_basetype(vm, value);
    if(fus_basetype_is_boxed(vm, basetype)){
        fus_box_t *box = fus_value_get_box(vm, value);
        fus_box_attach(vm, box);
    }
}




/***********************
 * VALUES (MALLOC ETC) *
 ***********************/

fus_index_t fus_values_alloc(fus_vm_t *vm, fus_len_t n_values){
    if(vm->values_len > FUS_VALUES_MAX - n_values){
        vm->errcode = FUS_ERRCODE_NO_MEM;
        return FUS_INDEX_NONE;
    }
    fus_index_t i = vm->values_len;
    vm->values_len += n_values;
    return i;
}

void fus_values_unalloc(fus_vm_t *vm, fus_len_t n_values){
    /* Intended for use immediately after fus_values_alloc, e.g. if the
    function which allocated the values encounters an error and wants to
    roll back */
    vm->values_len -= n_values;
}

fus_index_t fus_values_alloc_elems(fus_vm_t *vm, fus_len_t n_elems,
    fus_len_t elem_size, fus_len_t *n_values_ptr
){
    fus_len_t elems_per_value = sizeof(fus_value_t) / elem_size;
    fus_len_t n_values = n_elems / elems_per_value;
    if(n_values * elems_per_value < n_elems){
        /* integer division rounds down, but we wanted to round up,
        so we have to do it manually with an if stmt */
        n_values++;
    }
    *n_values_ptr = n_values;
    return fus_values_alloc(vm, n_values);
}




/*******
 * BOX *
 *******/

fus_box_t *fus_box_get(fus_vm_t *vm, fus_index_t i){
    return i == FUS_INDEX_NONE? fus_nullptr: &vm->boxes[i];
}

fus_index_t fus_box_get_i(fus_vm_t *vm, fus_box_t *box){
    return box == fus_nullptr? FUS_INDEX_NONE: box - vm->boxes;
}

void fus_box_init(fus_vm_t *vm, fus_box_t *box, fus_basetype_t basetype){
    box->basetype = basetype;
    box->refcount = 1;
}

void fus_box_cleanup(fus_vm_t *vm, fus_box_t *box){
    switch(box->basetype){
    case FUS_BASETYPE_STR: {
        fus_index_t data_i = fus_boxed_arr_get_data_i(vm, box);
        /* Unallocate the data somehow...
        Perhaps by telling next box how much free space is before
        its data? */
        break;
    }case FUS_BASETYPE_ARR: {
        fus_len_t len;
        fus_value_t *data = fus_boxed_arr_get_data(vm, box, &len);
        for(fus_index_t i = 0; i < len; i++){
            fus_value_detach(vm, data[i]);
        }
        /* Unallocate the data somehow...
        Perhaps by telling next box how much free space is before
        its data? */
        break;
    }case FUS_BASETYPE_OBJ: {
        fus_box_t *keys_box = fus_box_get(vm, box->u.obj.keys_i);
        fus_box_t *vals_box = fus_box_get(vm, box->u.obj.vals_i);
        fus_box_detach(vm, keys_box);
        fus_box_detach(vm, vals_box);
        break;
    }case FUS_BASETYPE_FUN: {
        /* TODO */
        break;
    }default:
        /* TODO: this is some kind of error, report it somehow */
        break;
    }
}

fus_index_t fus_box_alloc(fus_vm_t *vm, fus_basetype_t basetype){
    fus_len_t n_boxes = 1;
    if(vm->boxes_len > FUS_BOXES_MAX - n_boxes){
        vm->errcode = FUS_ERRCODE_NO_MEM;
        return FUS_INDEX_NONE;
    }
    fus_index_t i = vm->boxes_len;
    vm->boxes_len += n_boxes;
    fus_box_t *box = fus_box_get(vm, i);
    fus_box_init(vm, box, basetype);
    return i;
}

void fus_box_unalloc(fus_vm_t *vm){
    /* Intended for use immediately after fus_box_alloc, e.g. if the
    function which allocated the box encounters an error and wants to
    roll back */
    fus_len_t n_boxes = 1;
    vm->boxes_len -= n_boxes;
}

void fus_box_attach(fus_vm_t *vm, fus_box_t *box){
    box->refcount++;
}

void fus_box_detach(fus_vm_t *vm, fus_box_t *box){
    if(box->refcount == 0){
        /* TODO: this is some kind of error, but how do we report it?.. */
    }else box->refcount--;

    if(box->refcount == 0){
        fus_box_cleanup(vm, box);
        /* Now the fact that the box has refcount 0 should be enough for
        the GC sweep to find it.
        (So no need for box->live = false or whatever) */
    }
}



/*******
 * SYM *
 *******/


fus_sym_t *fus_sym_get(fus_vm_t *vm, fus_index_t i){
    return i == FUS_INDEX_NONE? fus_nullptr: &vm->syms[i];
}

fus_index_t fus_sym_get_i(fus_vm_t *vm, fus_sym_t *sym){
    return sym == fus_nullptr? FUS_INDEX_NONE: sym - vm->syms;
}

void fus_sym_init(fus_vm_t *vm, fus_sym_t *sym, fus_index_t str_i){
    sym->str_i = str_i;
}

fus_index_t fus_sym_alloc(fus_vm_t *vm, fus_index_t str_i){
    fus_len_t n_syms = 1;
    if(vm->syms_len > FUS_SYMS_MAX - n_syms){
        vm->errcode = FUS_ERRCODE_NO_MEM;
        return FUS_INDEX_NONE;
    }
    fus_index_t i = vm->syms_len;
    vm->syms_len += n_syms;
    fus_sym_t *sym = fus_sym_get(vm, i);
    fus_sym_init(vm, sym, str_i);
    return i;
}

fus_index_t fus_sym_get_or_create_from_str_i(fus_vm_t *vm,
    fus_index_t str_i
){
    for(fus_index_t i = 0; i < vm->syms_len; i++){
        fus_sym_t *sym = fus_sym_get(vm, i);
        if(sym->str_i != str_i)continue;
        return i;
    }
    return fus_sym_alloc(vm, str_i);
}

fus_index_t fus_sym_get_or_create(fus_vm_t *vm, const char *s){
    fus_len_t s_len = fus_strlen(vm, s);
    for(fus_index_t i = 0; i < vm->syms_len; i++){
        fus_sym_t *sym = fus_sym_get(vm, i);
        fus_box_t *boxed_str = fus_sym_get_boxed_str(vm, sym);
        const char *sym_s = fus_boxed_str_get_s(vm, boxed_str);
        if(!fus_strneq(vm, s, sym_s, s_len))continue;
        return i;
    }
    fus_index_t str_i = fus_str_create(vm, s);
    if(str_i == FUS_INDEX_NONE)return FUS_INDEX_NONE;
    fus_index_t new_i = fus_sym_alloc(vm, str_i);
    if(new_i == FUS_INDEX_NONE)goto unalloc_str;
    return new_i;

unalloc_str:
    fus_box_unalloc(vm);
    return FUS_INDEX_NONE;
}

fus_value_t fus_sym_get_or_create_as_value(fus_vm_t *vm, const char *s){
    fus_index_t sym_i = fus_sym_get_or_create(vm, s);
    return fus_value_from_sym_i(vm, sym_i);
}

fus_box_t *fus_sym_get_boxed_str(fus_vm_t *vm, fus_sym_t *sym){
    return fus_box_get(vm, sym->str_i);
}



/*******
 * ARR *
 *******/

void fus_arr_init(fus_vm_t *vm, struct fus_arr *arr, fus_index_t data_i,
    fus_len_t data_len, fus_len_t elem_size, fus_len_t elems_len
){
    arr->data_i = data_i;
    arr->data_len = data_len;
    arr->elem_size = elem_size;
    arr->elems_len = elems_len;
}

fus_index_t fus_arr_alloc_generic(fus_vm_t *vm, fus_basetype_t basetype,
    fus_len_t elems_len, fus_len_t elem_size, fus_value_t **data_ptr
){
    fus_index_t box_i = fus_box_alloc(vm, basetype);
    if(box_i == FUS_INDEX_NONE)return FUS_INDEX_NONE;

    fus_len_t data_len;
    fus_index_t data_i = fus_values_alloc_elems(vm, elems_len, elem_size,
        &data_len);
    if(data_i == FUS_INDEX_NONE)goto unalloc_box;

    fus_box_t *box = fus_box_get(vm, box_i);
    fus_arr_init(vm, &box->u.arr, data_i, data_len, elem_size, elems_len);
    fus_value_t *data = fus_value_get_ptr(vm, data_i);
    *data_ptr = data;
    return box_i;

unalloc_data:
    fus_values_unalloc(vm, data_len);
unalloc_box:
    fus_box_unalloc(vm);
    return FUS_INDEX_NONE;
}

fus_index_t fus_arr_alloc(fus_vm_t *vm, fus_len_t elems_len,
    fus_value_t **data_ptr
){
    return fus_arr_alloc_generic(vm, FUS_BASETYPE_ARR, elems_len,
        sizeof(fus_value_t), data_ptr);
}

fus_len_t fus_boxed_arr_len(fus_vm_t *vm, fus_box_t *box){
    return box->u.arr.data_len;
}

fus_index_t fus_boxed_arr_get_data_i(fus_vm_t *vm, fus_box_t *box){
    return box->u.arr.data_i;
}

fus_value_t *fus_boxed_arr_get_data(fus_vm_t *vm, fus_box_t *box,
    fus_len_t *len_ptr
){
    fus_index_t data_i = fus_boxed_arr_get_data_i(vm, box);
    *len_ptr = fus_boxed_arr_len(vm, box);
    return fus_value_get_ptr(vm, data_i);
}



/*******
 * OBJ *
 *******/

void fus_obj_init(fus_vm_t *vm, struct fus_obj *obj,
    fus_index_t keys_i, fus_index_t vals_i
){
    obj->keys_i = keys_i;
    obj->vals_i = vals_i;
}

fus_index_t fus_obj_alloc(fus_vm_t *vm, fus_index_t keys_i,
    fus_index_t vals_i
){
    fus_index_t box_i = fus_box_alloc(vm, FUS_BASETYPE_OBJ);
    if(box_i == FUS_INDEX_NONE)return FUS_INDEX_NONE;

    fus_box_t *box = fus_box_get(vm, box_i);
    fus_obj_init(vm, &box->u.obj, keys_i, vals_i);
    return box_i;
}

fus_index_t fus_obj_create_empty(fus_vm_t *vm){
    fus_len_t len = 0;

    fus_value_t *keys_data;
    fus_index_t keys_i = fus_arr_alloc(vm, len, &keys_data);
    if(keys_i == FUS_INDEX_NONE)return FUS_INDEX_NONE;

    fus_value_t *vals_data;
    fus_index_t vals_i = fus_arr_alloc(vm, len, &vals_data);
    if(vals_i == FUS_INDEX_NONE)goto unalloc_keys_data;

    fus_index_t box_i = fus_obj_alloc(vm, keys_i, vals_i);
    if(box_i == FUS_INDEX_NONE)goto unalloc_box;
    return box_i;

unalloc_box:
    fus_box_unalloc(vm);
unalloc_vals_data:
    fus_values_unalloc(vm, len);
unalloc_keys_data:
    fus_values_unalloc(vm, len);
    return FUS_INDEX_NONE;
}

fus_index_t fus_obj_create(fus_vm_t *vm, fus_index_t keys_i,
    fus_index_t vals_i
){
    return fus_obj_alloc(vm, keys_i, vals_i);
}

fus_box_t *fus_boxed_obj_get_boxed_keys(fus_vm_t *vm,
    fus_box_t *box
){
    return fus_box_get(vm, box->u.obj.keys_i);
}

fus_box_t *fus_boxed_obj_get_boxed_vals(fus_vm_t *vm,
    fus_box_t *box
){
    return fus_box_get(vm, box->u.obj.vals_i);
}

void fus_boxed_obj_add_entry(fus_vm_t *vm, fus_box_t *box,
    fus_value_t key, fus_value_t val, fus_value_t **data_ptr
){
    // todo...
}

fus_value_t fus_boxed_obj_get(fus_vm_t *vm, fus_box_t *box,
    fus_value_t search_key
){
    fus_box_t *keys = fus_boxed_obj_get_boxed_keys(vm, box);
    fus_len_t keys_len;
    fus_value_t *key_values = fus_boxed_arr_get_data(vm, keys, &keys_len);
    for(fus_index_t i = 0; i < keys_len; i++){
        fus_value_t key = key_values[i];
        if(key == search_key){
            fus_box_t *vals = fus_boxed_obj_get_boxed_vals(vm, box);
            fus_len_t vals_len;
            fus_value_t *val_values = fus_boxed_arr_get_data(vm, vals,
                &vals_len);
            return val_values[i];
        }
    }

    vm->errcode = FUS_ERRCODE_NOT_FOUND;
    return FUS_VALUE_ERR;
}



/***********************
 * STR CHAR STAR UTILS *
 ***********************/

fus_bool_t fus_strneq(fus_vm_t *vm, const char *s1, const char *s2,
    fus_len_t n
){
    /* quick n easy */
    for(fus_index_t i = n; i < n; i++){
        char c1 = *s1;
        char c2 = *s2;
        if(c1 == '\0' || c2 == '\0')break;
        if(c1 != c2)return fus_false;
        s1++;
        s2++;
    }
    return *s1 == *s2;
}

fus_len_t fus_strlen(fus_vm_t *vm, const char *s){
    /* quick n easy */
    fus_len_t len = 0;
    while(*s != '\0'){len++; s++;}
    return len;
}

void fus_values_strcpy(fus_vm_t *vm, fus_value_t *data, const char *s){
    /* quick n easy */
    char *data_s = (char *)data;
    while(*s != '\0'){
        *data_s = *s;
        data_s++;
        s++;
    }
}


/*******
 * STR *
 *******/

fus_index_t fus_str_alloc(fus_vm_t *vm, fus_len_t elems_len,
    fus_value_t **data_ptr
){
    return fus_arr_alloc_generic(vm, FUS_BASETYPE_STR, elems_len,
        sizeof(char), data_ptr);
}

fus_index_t fus_str_create(fus_vm_t *vm, const char *s){
    fus_len_t s_len = fus_strlen(vm, s);
    fus_value_t *data;
    fus_index_t box_i = fus_str_alloc(vm, s_len, &data);
    if(box_i == FUS_INDEX_NONE)return FUS_INDEX_NONE;

    fus_values_strcpy(vm, data, s);
    return box_i;
}

char *fus_boxed_str_get_s(fus_vm_t *vm, fus_box_t *box){
    fus_value_t *data = fus_value_get_ptr(vm, box->u.arr.data_i);
    return (char *)data;
}



/******
 * VM *
 ******/

void fus_vm_init(fus_vm_t *vm){
    vm->errcode = FUS_ERRCODE_OK;
    vm->syms_len = 0;
    vm->boxes_len = 0;
    vm->values_len = 0;
    vm->frames_len = 0;
}
