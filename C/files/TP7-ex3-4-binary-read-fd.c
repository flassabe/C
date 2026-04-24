#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct _list_element {
	int value;
	struct _list_element *next; // Points to next element, NULL if this is the last one
	struct _list_element *prev; // Points to previous element, NULL if this is the first one
} list_element_t;

typedef struct {
	list_element_t *head; // Points to first element, NULL if list is empty
	list_element_t *tail; // Points to last element, NULL if list is empty
} list_t;

/* All functions below: you must implement them */
void add_int_to_list(int value, list_t *list); // Add in order
void clear_list(list_t *list); // Free all elements
void display_list(list_t *list); // Display the list
void save_to_file(char *filename, list_t *list); // For exercise 4

/* List usage will be something like: */
int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s numbers_file\n", argv[0]);
    return -1;
  }
	int numbers_file = open(argv[1], O_RDONLY);
  if (numbers_file == -1) {
    printf("Could not open file %s\n", argv[1]);
    return -1;
  }
	list_t numbers = {.head=NULL, .tail=NULL,}; // Init empty list
  int a_value;
	while (read(numbers_file, &a_value, sizeof(int)) == sizeof(int)) { // One int was read
		add_int_to_list(a_value, &numbers);
	}
  close(numbers_file);
	display_list(&numbers); // Display our numbers in order
  save_to_file("output.bin", &numbers);
	clear_list(&numbers); // Free memory allocated
	return 0;
}

void add_int_to_list(int value, list_t *list) { // Add in order
  if (!list)
    return;
  list_element_t *new_element = malloc(sizeof(list_element_t));
  if (!new_element)
    return;

  new_element->value = value;
  if (!list->head) {
    new_element->next = NULL;
    new_element->prev = NULL;
    list->head = new_element;
    list->tail = new_element;
  } else {
    list_element_t *ptr = list->head;
    while(ptr && value > ptr->value)
      ptr = ptr->next;
    if (!ptr) { // Add to tail
      list->tail->next = new_element;
      new_element->prev = list->tail;
      new_element->next = NULL;
      list->tail = new_element;
    } else if (ptr->prev == NULL) { // Add to head
      new_element->next = list->head;
      new_element->prev = NULL;
      list->head->prev = new_element;
      list->head = new_element;
    } else { // Add between two elements
      new_element->next = ptr;
      new_element->prev = ptr->prev;
      new_element->prev->next = new_element;
      ptr->prev = new_element;
    }
  }
}

void clear_list(list_t *list) { // Free all elements
  if (!list)
    return;
  list_element_t *ptr = list->head;
  while(ptr) {
    list->head = ptr->next;
    free(ptr);
    ptr = list->head;
  }
}

void display_list(list_t *list) { // Display the list
  list_element_t *ptr = list->head;
  printf("List:\n");
  while (ptr) {
    printf("%d\n", ptr->value);
    ptr = ptr->next;
  }
}

void save_to_file(char *filename, list_t *list) { // For exercise 4
  int f = open(filename, O_WRONLY);
  if (!f)
    return;

  list_element_t *ptr = list->head;
  while (ptr) {
    write(f, &ptr->value, sizeof(int));
    ptr = ptr->next;
  }

  close(f);
}
