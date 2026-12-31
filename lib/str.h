#ifndef SYP_STRING_H
#define SYP_STRING_H

#include "t.h"

void cstr_map(char* s, char (*f)(char));
usize cstr_len(const char* s);
cmp_t cstr_compare(const char* s1, const char* s2);
bool cstr_equals(const char* s1, const char* s2);
bool cstr_starts_with(const char* s1, const char* s2);
bool cstr_ends_with(const char* s1, const char* s2);
bool cstr_contains(const char* s1, const char* s2);

bool cstr_if_any(const char* s1, const char** s_arr, bool (*checker)(const char*, const char*));
bool cstr_if_all(const char* s1, const char** s_arr, bool (*checker)(const char*, const char*));
const char* cstr_find_any(const char* s1, const char** s_arr, bool (*checker)(const char*, const char*));

void str_map(str_t s, uint8_t (*f)(uint8_t));
cmp_t str_compare(strv_t s1, strv_t s2);
bool str_equals(strv_t s1, strv_t s2);
bool str_starts_with(strv_t s1, strv_t s2);
bool str_ends_with(strv_t s1, strv_t s2);
bool str_contains(strv_t s1, strv_t s2);

#endif
