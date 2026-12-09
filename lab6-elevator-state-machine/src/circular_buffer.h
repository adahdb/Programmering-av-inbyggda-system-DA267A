#ifndef CIRCULAR_BUFFER_H
#define CIRCULAR_BUFFER_H

/*
 * Circular buffer from Lab 2, used here as the queue of travel needs.
 *
 * head = index of the oldest element, tail = index of the newest element.
 * count = number of stored elements (solves the "empty or full" problem).
 * A full buffer does not accept new elements (addElement returns INT_MIN).
 */
struct circularBuffer{
  int * data;
  int head;
  int tail;
  int maxLength;
  int count;
};

void initCircularBuffer(struct circularBuffer* bufferPtr, int* data, int maxLen);
int contains(struct circularBuffer* bufferPtr, int value);
int addElement(struct circularBuffer* bufferPtr, int value);
int removeValue(struct circularBuffer* bufferPtr, int value);
int removeHead(struct circularBuffer* bufferPtr);
void printBuffer(struct circularBuffer* bufferPtr);

#endif
