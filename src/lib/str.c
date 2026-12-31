#include "str.h"

void cstr_map(char* s, char (*f)(char)) {
  if(!s || !f) return;
  while(*s) {
    *s = f(*s);
    s++;
  }
}
usize cstr_len(cstr s) {
  if(!s) return 0;
  cstr tmp = s;
  while(*tmp++);
  return (usize)(tmp - s - 1);
}
cmp_t cstr_compare(cstr s1, cstr s2) {
  if(!s1 && !s2) return cmp_eq;
  if(!s1) return cmp_lt;
  if(!s2) return cmp_gt;

  while(*s1 && *s2) {
    if(*s1 != *s2) return *s1 < *s2 ? cmp_lt : cmp_gt;
    s1++;
    s2++;
  }
  return *s1 < *s2 ? cmp_lt : *s1 > *s2 ? cmp_gt : cmp_eq;
}
bool cstr_equals(cstr s1, cstr s2) {
  if(!s1 || !s2) return s1 == s2;
  while(*s1 == *s2) {
    if(*s1 == '\0') return true;
    s1++;
    s2++;
  }
  return false;
}
bool cstr_starts_with(cstr s1, cstr s2) {
  if(!s1 || !s2) return false;
  if(*s2 == '\0') return true;

  while(*s1 == *s2 && *s2 != '\0') {
    s1++;
    s2++;
  }
  return *s2 == '\0';
}
bool cstr_ends_with(cstr s1, cstr s2) {
  if(!s1 || !s2) return false;
  usize len_s1 = cstr_len(s1);
  usize len_s2 = cstr_len(s2);
  if(len_s2 > len_s1) return false;

  s1 += (len_s1 - len_s2);
  while(*s1 != '\0' && *s1 == *s2) {
    s1++;
    s2++;
  }
  return *s1 == *s2;
}
bool cstr_contains(cstr s1, cstr s2) {
  if(!s1 || !s2) return false;
  usize len_s1 = cstr_len(s1);
  usize len_s2 = cstr_len(s2);
  if(len_s2 > len_s1) return false;

  usize i = 0;
  while(i <= len_s1 - len_s2) {
    usize j = 0;
    while(j < len_s2 && s1[i + j] == s2[j]) { j++; }
    if(j == len_s2) return true;
    i++;
  }
  return false;
}

bool cstr_if_any(cstr s1, cstr* s_arr, bool (*checker)(cstr, cstr)) {
  if(!s1 || !s_arr || !checker) return false;
  for(cstr* curr = s_arr; *curr != NULL; curr++) {
    if(checker(s1, *curr)) { return true; }
  }
  return false;
}
bool cstr_if_all(cstr s1, cstr* s_arr, bool (*checker)(cstr, cstr)) {
  if(!s1 || !s_arr || !checker) return false;
  for(cstr* curr = s_arr; *curr; curr++) {
    if(!checker(s1, *curr)) { return false; }
  }
  return true;
}
cstr cstr_find_any(cstr s1, cstr* s_arr, bool (*checker)(cstr, cstr)) {
  if(!s1 || !s_arr || !checker) return NULL;

  for(cstr* curr = s_arr; *curr; curr++) {
    if(checker(s1, *curr)) { return *curr; }
  }

  return NULL;
}

void str_map(str s, u8 (*f)(u8)) {
  if(!s.data || !f) return;
  while(s.len--) {
    *s.data = f(*s.data);
    s.data++;
  }
}
cmp_t str_compare(strv s1, strv s2) {
  usize min_len = s1.len < s2.len ? s1.len : s2.len;
  if(min_len > 0) {
    if(!s1.data && !s2.data) return cmp_eq;
    if(!s1.data) return cmp_lt;
    if(!s2.data) return cmp_gt;
  }
  while(min_len--) {
    if(*s1.data != *s2.data) { return *s1.data < *s2.data ? cmp_lt : cmp_gt; }
    s1.data++;
    s2.data++;
  }
  return s1.len < s2.len ? cmp_lt : s1.len > s2.len ? cmp_gt : cmp_eq;
}
bool str_equals(strv s1, strv s2) {
  if(s1.len != s2.len) return false;
  if(s1.len == 0) return true;
  if(!s1.data || !s2.data) return false;
  while(s2.len--) {
    if(*s2.data++ != *s1.data++) return false;
  }
  return true;
}
bool str_starts_with(strv s1, strv s2) {
  if(s2.len > s1.len) return false;
  if(s2.len == 0) return (s1.len == 0 || s1.data != NULL);
  if(!s1.data || !s2.data) return false;
  while(s2.len--) {
    if(*s2.data++ != *s1.data++) return false;
  }
  return true;
}
bool str_ends_with(strv s1, strv s2) {
  if(s2.len > s1.len) return false;
  if(s2.len == 0) return (s1.len == 0 || s1.data != NULL);
  if(!s1.data || !s2.data) return false;
  s1.data += (s1.len - s2.len);
  while(s2.len--) {
    if(*s2.data++ != *s1.data++) return false;
  }
  return true;
}
bool str_contains(strv s1, strv s2) {
  if(s2.len > s1.len) return false;
  if(s2.len == 0) return (s1.len == 0 || s1.data != NULL);
  if(!s1.data || !s2.data) return false;
  usize max_start = s1.len - s2.len;
  for(usize i = 0; i <= max_start; i++) {
    bool match = true;
    for(usize j = 0; j < s2.len; j++) {
      if(s1.data[i + j] != s2.data[j]) {
        match = false;
        break;
      }
    }
    if(match) return true;
  }
  return false;
}
