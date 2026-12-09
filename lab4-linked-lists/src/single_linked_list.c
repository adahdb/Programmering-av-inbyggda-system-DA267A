#include<stdlib.h>
#include<stdio.h>
#include<limits.h>
#include"single_linked_list.h"



int addElementSingleLinkedList(struct singleLinkedList* list, int value){
  // create the new element
  struct singleLinkedListElement* newElement = malloc(sizeof(struct singleLinkedListElement));
  if (newElement == NULL) {
    return INT_MIN;   // out of memory
  }
  newElement->data = value;
  newElement->next = NULL;

  // empty list, or the new value is smaller than the first: put it first
  if (list->first == NULL || value < list->first->data) {
    newElement->next = list->first;
    list->first = newElement;
    return value;
  }

  // otherwise walk until the next element is bigger than value
  // (duplicates are placed after the existing equal values)
  struct singleLinkedListElement* current = list->first;
  while (current->next != NULL && current->next->data <= value) {
    current = current->next;
  }

  // insert the new element after current
  newElement->next = current->next;
  current->next = newElement;
  return value;
} 

void initSingleLinkedList(struct singleLinkedList* list) {
  list->first = NULL;
}

int removeFirstElementSingleLinkedList(struct singleLinkedList* list){
  if (list->first == NULL) {
    return INT_MIN;   // empty list
  }

  struct singleLinkedListElement* toRemove = list->first;
  int value = toRemove->data;

  list->first = toRemove->next;
  free(toRemove);
  return value;
} 


int removeLastElementSingleLinkedList(struct singleLinkedList* list){
  if (list->first == NULL) {
    return INT_MIN;   // empty list
  }

  // only one element: it is both first and last
  if (list->first->next == NULL) {
    int value = list->first->data;
    free(list->first);
    list->first = NULL;
    return value;
  }

  // find the second last element
  struct singleLinkedListElement* current = list->first;
  while (current->next->next != NULL) {
    current = current->next;
  }

  int value = current->next->data;
  free(current->next);
  current->next = NULL;
  return value;
} 
