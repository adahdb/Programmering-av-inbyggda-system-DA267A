#include<stdlib.h>
#include<limits.h>
#include"double_linked_list.h"




int addElementDoubleLinkedList(struct doubleLinkedList* list, int value){
  // create the new element
  struct doubleLinkedListElement* newElement = malloc(sizeof(struct doubleLinkedListElement));
  if (newElement == NULL) {
    return INT_MIN;   // out of memory
  }
  newElement->data = value;
  newElement->next = NULL;
  newElement->previous = NULL;

  // empty list: the new element is both first and last
  if (list->first == NULL) {
    list->first = newElement;
    list->last = newElement;
    return value;
  }

  // smaller than the first element: put it first
  if (value < list->first->data) {
    newElement->next = list->first;
    list->first->previous = newElement;
    list->first = newElement;
    return value;
  }

  // search from the beginning until the next element is bigger than value
  // (duplicates are placed after the existing equal values)
  struct doubleLinkedListElement* current = list->first;
  while (current->next != NULL && current->next->data <= value) {
    current = current->next;
  }

  // insert the new element after current
  newElement->next = current->next;
  newElement->previous = current;
  if (current->next != NULL) {
    current->next->previous = newElement;
  } else {
    list->last = newElement;   // added at the end
  }
  current->next = newElement;
  return value;
} 


void initDoubleLinkedList(struct doubleLinkedList* list) {
  list->first = NULL;
  list->last = NULL;
}


int removeFirstElementDoubleLinkedList(struct doubleLinkedList* list){
  if (list->first == NULL) {
    return INT_MIN;   // empty list
  }

  struct doubleLinkedListElement* toRemove = list->first;
  int value = toRemove->data;

  list->first = toRemove->next;
  if (list->first != NULL) {
    list->first->previous = NULL;
  } else {
    list->last = NULL;   // the list is now empty
  }

  free(toRemove);
  return value;
} 


int removeLastElementDoubleLinkedList(struct doubleLinkedList* list) {
  if (list->first == NULL) {
    return INT_MIN;   // empty list
  }

  struct doubleLinkedListElement* toRemove = list->last;
  int value = toRemove->data;

  list->last = toRemove->previous;
  if (list->last != NULL) {
    list->last->next = NULL;
  } else {
    list->first = NULL;   // the list is now empty
  }

  free(toRemove);
  return value;
}
