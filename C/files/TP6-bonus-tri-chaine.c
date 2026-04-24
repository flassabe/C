#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

bool is_less(char *s1, char *s2) {
  if (strlen(s1) < strlen(s2))
    return true;
  if (strlen(s1) > strlen(s2))
    return false;
  if (strcmp(s1, s2) < 0)
    return true;
  return false;
}

typedef struct _list_element {
  struct _list_element *prev;
  char *value;
  struct _list_element *next;
} list_element;

list_element *add_element(char *value, list_element *list) {
  if (list == NULL) {
    list = malloc(sizeof(list_element));
    list->prev = NULL;
    list->next = NULL;
    list->value = value;
    return list;
  }

  list_element *it = list;
  list_element *p_it;
  while(it != NULL) {
    if (is_less(value, it->value)) {
      list_element *new_element = malloc(sizeof(list_element));
      new_element->prev = it->prev;
      new_element->next = it;
      new_element->value = value;
      if (it->prev == NULL)
        list = new_element;
      else
        it->prev->next = new_element;
      it->prev = new_element;
      return list;
    }
    p_it = it;
    it = it->next;
  }
  p_it->next = malloc(sizeof(list_element));
  p_it->next->prev = p_it;
  p_it->next->next = NULL;
  p_it->next->value = value;
  return list;
}

void free_list(list_element **list) {
  list_element *it = *list;
  while(it != NULL) {
    list_element *next_target = it;
    it = it->next;
    free(next_target);
  }
  *list = NULL;
}

int main(int argc, char *argv[]) {
  if (argc < 2)
    return 0; // None to sort and display

  if (argc == 2) {
    printf("%s\n", argv[1]); // Only one: it is already sorted
    return 0;
  }

  list_element *args = NULL;
  for (int i=1; i<argc; ++i) {
    args = add_element(argv[i], args);
  }
  list_element *it = args;
  while (it != NULL) {
    printf("%s\n", it->value);
    it = it->next;
  }

  free_list(&args);

  return 0;
}
