#include <stdio.h>
#include <limits.h>
#include "circular_buffer.h"

// Circular buffer from Lab 2.

void initCircularBuffer(struct circularBuffer* bufferPtr, int* data, int maxLength) {
  bufferPtr->data = data;
  bufferPtr->head = 0;
  bufferPtr->tail = 0;
  bufferPtr->maxLength = maxLength;
  bufferPtr->count = 0;
}

int contains(struct circularBuffer* bufferPtr, int value) {
  int index = bufferPtr->head;
  for (int i = 0; i < bufferPtr->count; i++) {
    if (bufferPtr->data[index] == value) {
      return value;
    }
    index = (index + 1) % bufferPtr->maxLength;
  }
  return INT_MIN;
}

int addElement(struct circularBuffer* bufferPtr, int value) {
  if (bufferPtr->count == bufferPtr->maxLength) {
    return INT_MIN;   
  }
  if (bufferPtr->count == 0) {
    bufferPtr->tail = bufferPtr->head;
  } else {
    bufferPtr->tail = (bufferPtr->tail + 1) % bufferPtr->maxLength;
  }
  bufferPtr->data[bufferPtr->tail] = value;
  bufferPtr->count++;
  return value;
}

int removeValue(struct circularBuffer* bufferPtr, int value) {
  if (contains(bufferPtr, value) == INT_MIN) {
    return INT_MIN;
  }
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
  if (bufferPtr->count == 0) {
    return INT_MIN;   
  }
  int value = bufferPtr->data[bufferPtr->head];
  bufferPtr->head = (bufferPtr->head + 1) % bufferPtr->maxLength;
  bufferPtr->count--;
  if (bufferPtr->count == 0) {
    bufferPtr->tail = bufferPtr->head;
  }
  return value;
}

void printBuffer(struct circularBuffer* bufferPtr) {
  printf("  Queue: ");
  int index = bufferPtr->head;
  for (int i = 0; i < bufferPtr->count; i++) {
    printf("%d ", bufferPtr->data[index]);
    index = (index + 1) % bufferPtr->maxLength;
  }
  printf(" (head = %d, tail = %d, count = %d)\n", bufferPtr->head, bufferPtr->tail, bufferPtr->count);
}
