#ifndef SYP_STRING_H
#define SYP_STRING_H

#include "../def.h"

void cstr_map(char* s, char (*f)(char));
usize cstr_len(cstr s);
cmp_t cstr_compare(cstr s1, cstr s2);
bool cstr_equals(cstr s1, cstr s2);
bool cstr_starts_with(cstr s1, cstr s2);
bool cstr_ends_with(cstr s1, cstr s2);
bool cstr_contains(cstr s1, cstr s2);

bool cstr_if_any(cstr s1, cstr* s_arr, bool (*checker)(cstr, cstr));
bool cstr_if_all(cstr s1, cstr* s_arr, bool (*checker)(cstr, cstr));
cstr cstr_find_any(cstr s1, cstr* s_arr, bool (*checker)(cstr, cstr));

void str_map(str s, u8 (*f)(u8));
cmp_t str_compare(strv s1, strv s2);
bool str_equals(strv s1, strv s2);
bool str_starts_with(strv s1, strv s2);
bool str_ends_with(strv s1, strv s2);
bool str_contains(strv s1, strv s2);

#endif
