
#include "includes.h"


fus_index_t fus_get_sym_i(fus_value_t value){
    return FUS_GET_SYM_I(value);
}

fus_index_t fus_get_box_i(fus_value_t value){
    return FUS_GET_BOX_I(value);
}

fus_int_t fus_get_int(fus_value_t value){
    return FUS_GET_INT(value);
}

fus_box_t *fus_get_box(fus_vm_t *vm, fus_value_t value){
    fus_index_t box_i = FUS_GET_BOX_I(value);
    return &vm->boxes[box_i];
}

fus_type_t fus_get_type(fus_vm_t *vm, fus_value_t value){
    if(value <= FUS_VALUE_NULL)return FUS_NULL;
    if(value <= FUS_VALUE_F)return FUS_BOOL;
    if(value < FUS_VALUE_BOX)return FUS_SYM;
    if(value < FUS_VALUE_INT){
        fus_box_t *box = fus_get_box(vm, value);
        return box->type;
    }
    return FUS_INT;
}
