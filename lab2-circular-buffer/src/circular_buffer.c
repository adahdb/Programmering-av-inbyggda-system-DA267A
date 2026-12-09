#include <stdio.h>
#include <limits.h>
#include "circular_buffer.h"



void initCircularBuffer(struct circularBuffer* bufferPtr, int* data, int maxLength) {
  bufferPtr->data = data;
  bufferPtr->head = 0;
  bufferPtr->tail = 0;
  bufferPtr->maxLength = maxLength;
  bufferPtr->count = 0;
}


int contains(struct circularBuffer* bufferPtr, int value) {
  int index = bufferPtr->head;

  // go through all elements, starting at head
  for (int i = 0; i < bufferPtr->count; i++) {
    if (bufferPtr->data[index] == value) {
      return value;
    }
    index = (index + 1) % bufferPtr->maxLength;   // next index, wraps around to 0
  }

  return INT_MIN;
}


int addElement(struct circularBuffer* bufferPtr, int value) {
  // buffer full: do not add anything
  if (bufferPtr->count == bufferPtr->maxLength) {
    return INT_MIN;
  }

  if (bufferPtr->count == 0) {
    // empty buffer: the new element goes where head is
    bufferPtr->tail = bufferPtr->head;
  } else {
    // otherwise one step after the current tail
    bufferPtr->tail = (bufferPtr->tail + 1) % bufferPtr->maxLength;
  }

  bufferPtr->data[bufferPtr->tail] = value;
  bufferPtr->count++;
  return value;
}


int removeValue(struct circularBuffer* bufferPtr, int value) {
  // nothing to remove
  if (contains(bufferPtr, value) == INT_MIN) {
    return INT_MIN;
  }

  // Take every element out from the head once. Elements we want to keep
  // are added back at the tail, so the order stays the same.
  int elements = bufferPtr->count;
  for (int i = 0; i < elements; i++) {
    int current = removeHead(bufferPtr);
    if (current != value) {
      addElement(bufferPtr, current);
    }
  }

  return value;
}


int removeHead(struct circularBuffer* bufferPtr) {
  // empty buffer
  if (bufferPtr->count == 0) {
    return INT_MIN;
  }

  int value = bufferPtr->data[bufferPtr->head];
  bufferPtr->head = (bufferPtr->head + 1) % bufferPtr->maxLength;
  bufferPtr->count--;

  // buffer became empty: let tail follow head
  if (bufferPtr->count == 0) {
    bufferPtr->tail = bufferPtr->head;
  }

  return value;
}


void printBuffer(struct circularBuffer* bufferPtr) {
  printf("  Buffer: ");

  int index = bufferPtr->head;
  for (int i = 0; i < bufferPtr->count; i++) {
    printf("%d ", bufferPtr->data[index]);
    index = (index + 1) % bufferPtr->maxLength;
  }

  printf("  (head = %d, tail = %d, count = %d)\n", bufferPtr->head, bufferPtr->tail, bufferPtr->count);
}
