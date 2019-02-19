

/*********
 * VALUE *
 *********/

fus_index_t fus_value_to_sym_i(fus_vm_t *vm, fus_value_t value);
fus_index_t fus_value_to_box_i(fus_vm_t *vm, fus_value_t value);
int fus_value_to_int(fus_vm_t *vm, fus_value_t value);
fus_value_t fus_value_from_sym_i(fus_vm_t *vm, fus_index_t sym_i);
fus_value_t fus_value_from_box_i(fus_vm_t *vm, fus_index_t box_i);
fus_value_t fus_value_from_int(fus_vm_t *vm, int i);
fus_box_t *fus_value_get_box(fus_vm_t *vm, fus_value_t value);
fus_basetype_t fus_value_get_basetype(fus_vm_t *vm, fus_value_t value);


/******
 * VM *
 ******/

void fus_vm_init(fus_vm_t *vm);
void fus_vm_cleanup(fus_vm_t *vm);
