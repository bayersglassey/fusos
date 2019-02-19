
#include "includes.h"



/*********
 * VALUE *
 *********/

fus_index_t fus_value_to_sym_i(fus_vm_t *vm, fus_value_t value){
    return FUS_VALUE_TO_SYM_I(value);
}

fus_index_t fus_value_to_box_i(fus_vm_t *vm, fus_value_t value){
    return FUS_VALUE_TO_BOX_I(value);
}

int fus_value_to_int(fus_vm_t *vm, fus_value_t value){
    return FUS_VALUE_TO_INT(value);
}

fus_value_t fus_value_from_sym_i(fus_vm_t *vm, fus_index_t sym_i){
    return FUS_VALUE_FROM_SYM_I(sym_i);
}

fus_value_t fus_value_from_box_i(fus_vm_t *vm, fus_index_t box_i){
    return FUS_VALUE_FROM_BOX_I(box_i);
}

fus_value_t fus_value_from_int(fus_vm_t *vm, int i){
    return FUS_VALUE_FROM_INT(i);
}

fus_box_t *fus_value_get_box(fus_vm_t *vm, fus_value_t value){
    fus_index_t box_i = fus_value_to_box_i(vm, value);
    return &vm->boxes[box_i];
}

fus_basetype_t fus_value_get_basetype(fus_vm_t *vm, fus_value_t value){
    if(value <= FUS_VALUE_NULL)return FUS_BASETYPE_NULL;
    if(value <= FUS_VALUE_F)return FUS_BASETYPE_BOOL;
    if(value < FUS_VALUE_BOX)return FUS_BASETYPE_SYM;
    if(value < FUS_VALUE_INT){
        fus_box_t *box = fus_value_get_box(vm, value);
        return box->basetype;
    }
    return FUS_BASETYPE_INT;
}




/***********************
 * VALUES (MALLOC ETC) *
 ***********************/

fus_index_t fus_malloc(fus_vm_t *vm, fus_len_t len){
    if(vm->values_len > FUS_VALUES_MAX - len){
        vm->errcode = FUS_ERRCODE_NO_MEM;
        return FUS_INDEX_NONE;
    }
    fus_index_t i = vm->values_len;
    vm->values_len += len;
    return i;
}

void fus_free(fus_vm_t *vm, fus_index_t i){
    /* for now, memory is never freed... */
}



/*******
 * BOX *
 *******/

void fus_box_init(fus_vm_t *vm, fus_box_t *box, fus_basetype_t basetype){
    box->basetype = basetype;
    box->refcount = 0;
}

void fus_box_cleanup(fus_vm_t *vm, fus_box_t *box){
    /* ... */
}



/*******
 * STR *
 *******/

fus_index_t fus_str_new(fus_vm_t *vm, const char *s){
    /* TODO */
    return FUS_INDEX_NONE;
}


/******
 * VM *
 ******/

void fus_vm_init(fus_vm_t *vm){
    int i;
    vm->syms_len = 0;
    vm->boxes_len = 0;
    vm->frames_len = 0;
}

void fus_vm_cleanup(fus_vm_t *vm){
    int i;
    for(i = 0; i < vm->syms_len; i++){
        /* fus_sym_cleanup(vm, &vm->syms[i]); */
    }
    for(i = 0; i < vm->boxes_len; i++){
        /* fus_box_cleanup(vm, &vm->boxes[i]); */
    }
    for(i = 0; i < vm->frames_len; i++){
        /* fus_frame_cleanup(vm, &vm->frames[i]); */
    }
}

