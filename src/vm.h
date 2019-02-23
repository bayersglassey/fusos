

/*********
 * VALUE *
 *********/


fus_value_t fus_value_get(fus_vm_t *vm, fus_index_t i);
fus_value_t *fus_value_get_ptr(fus_vm_t *vm, fus_index_t i);
fus_index_t fus_value_to_sym_i(fus_vm_t *vm, fus_value_t value);
fus_index_t fus_value_to_box_i(fus_vm_t *vm, fus_value_t value);
fus_int_t fus_value_to_int(fus_vm_t *vm, fus_value_t value);
fus_bool_t fus_value_to_bool(fus_vm_t *vm, fus_value_t value);
fus_value_t fus_value_from_sym_i(fus_vm_t *vm, fus_index_t sym_i);
fus_value_t fus_value_from_box_i(fus_vm_t *vm, fus_index_t box_i);
fus_value_t fus_value_from_int(fus_vm_t *vm, fus_int_t i);
fus_value_t fus_value_from_bool(fus_vm_t *vm, fus_bool_t b);
fus_box_t *fus_value_get_box(fus_vm_t *vm, fus_value_t value);
fus_sym_t *fus_value_get_sym(fus_vm_t *vm, fus_value_t value);
fus_basetype_t fus_value_get_basetype(fus_vm_t *vm, fus_value_t value);
fus_bool_t fus_basetype_is_boxed(fus_vm_t *vm, fus_basetype_t basetype);
void fus_value_detach(fus_vm_t *vm, fus_value_t value);
void fus_value_attach(fus_vm_t *vm, fus_value_t value);


/*******
 * BOX *
 *******/

fus_box_t *fus_box_get(fus_vm_t *vm, fus_index_t i);
fus_index_t fus_box_get_i(fus_vm_t *vm, fus_box_t *box);
void fus_box_attach(fus_vm_t *vm, fus_box_t *box);
void fus_box_detach(fus_vm_t *vm, fus_box_t *box);


/*******
 * SYM *
 *******/


fus_sym_t *fus_sym_get(fus_vm_t *vm, fus_index_t i);
fus_index_t fus_sym_get_i(fus_vm_t *vm, fus_sym_t *sym);
fus_index_t fus_sym_get_or_create(fus_vm_t *vm, const char *s);
fus_value_t fus_sym_get_or_create_as_value(fus_vm_t *vm, const char *s);
fus_box_t *fus_sym_get_boxed_str(fus_vm_t *vm, fus_sym_t *sym);



/*******
 * ARR *
 *******/

fus_index_t fus_arr_alloc(fus_vm_t *vm, fus_len_t elems_len,
    fus_value_t **data_ptr);
fus_len_t fus_boxed_arr_len(fus_vm_t *vm, fus_box_t *box);
fus_index_t fus_boxed_arr_get_data_i(fus_vm_t *vm, fus_box_t *box);
fus_value_t *fus_boxed_arr_get_data(fus_vm_t *vm, fus_box_t *box,
    fus_len_t *len_ptr);


/*******
 * OBJ *
 *******/

fus_index_t fus_obj_alloc(fus_vm_t *vm, fus_index_t keys_i,
    fus_index_t vals_i);
fus_box_t *fus_boxed_obj_get_boxed_keys(fus_vm_t *vm,
    fus_box_t *box);
fus_box_t *fus_boxed_obj_get_boxed_vals(fus_vm_t *vm,
    fus_box_t *box);
fus_value_t fus_boxed_obj_get(fus_vm_t *vm, fus_box_t *box,
    fus_value_t search_key);
fus_index_t fus_obj_create_empty(fus_vm_t *vm);
fus_index_t fus_obj_create(fus_vm_t *vm, fus_index_t keys_i,
    fus_index_t vals_i);


/***********************
 * STR CHAR STAR UTILS *
 ***********************/

fus_bool_t fus_strneq(fus_vm_t *vm, const char *s1, const char *s2,
    fus_len_t n);
fus_len_t fus_strlen(fus_vm_t *vm, const char *s);
void fus_values_strcpy(fus_vm_t *vm, fus_value_t *data, const char *s);


/*******
 * STR *
 *******/

fus_index_t fus_str_create(fus_vm_t *vm, const char *s);
char *fus_boxed_str_get_s(fus_vm_t *vm, fus_box_t *box);


/******
 * VM *
 ******/

void fus_vm_init(fus_vm_t *vm);
void fus_vm_cleanup(fus_vm_t *vm);
