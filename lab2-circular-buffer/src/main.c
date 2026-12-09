#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <esp32/rom/ets_sys.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "circular_buffer.h"

/*
 * Change the value of BUFFER_SIZE if you want to change the size of the buffer.
 */
#define BUFFER_SIZE 4

static int *bufferArray;   /* allocated with malloc in app_main, as in the startup code */
static struct circularBuffer buffer;

static int passed = 0;
static int failed = 0;

/* Prints PASS or FAIL for one check and counts the result. */
static void check(int condition, const char *description)
{
    if (condition)
    {
        printf("  PASS: %s\n", description);
        passed++;
    }
    else
    {
        printf("  FAIL: %s\n", description);
        failed++;
    }
}

/* Starts every test with an empty buffer where head = tail = 0. */
static void reset(void)
{
    for (int i = 0; i < BUFFER_SIZE; i++)
    {
        bufferArray[i] = 0;
    }
    initCircularBuffer(&buffer, bufferArray, BUFFER_SIZE);
}

/* Moves head (and tail) of an empty buffer to index "pos" by adding and
   removing elements. Used to test wrap-around at different positions. */
static void moveHeadTo(int pos)
{
    for (int i = 0; i < pos; i++)
    {
        addElement(&buffer, -1);
        removeHead(&buffer);
    }
}

/* ===================== BLACK BOX TESTS ===================== */

static void blackBox1(void)
{
    printf("\nBlack box 1: add one element, remove one element\n");
    reset();
    addElement(&buffer, 7);
    printBuffer(&buffer);
    int removed = removeHead(&buffer);
    check(removed == 7, "removed element equals added element (7)");
}

static void blackBox2(void)
{
    printf("\nBlack box 2: add two elements, remove two elements\n");
    reset();
    addElement(&buffer, 1);
    addElement(&buffer, 2);
    printBuffer(&buffer);
    int first = removeHead(&buffer);
    int second = removeHead(&buffer);
    check(first == 1 && second == 2, "elements removed in the same order as added (1, 2)");
}

static void blackBox3(void)
{
    printf("\nBlack box 3: add BUFFER_SIZE elements, remove BUFFER_SIZE elements\n");
    reset();
    for (int i = 0; i < BUFFER_SIZE; i++)
    {
        addElement(&buffer, 10 + i);
    }
    printBuffer(&buffer);
    int ok = 1;
    for (int i = 0; i < BUFFER_SIZE; i++)
    {
        if (removeHead(&buffer) != 10 + i)
        {
            ok = 0;
        }
    }
    check(ok, "all elements removed in the same order as added");
}

static void blackBox4(void)
{
    printf("\nBlack box 4: add BUFFER_SIZE+1 elements\n");
    reset();
    for (int i = 0; i < BUFFER_SIZE; i++)
    {
        addElement(&buffer, 10 + i);
    }
    int result = addElement(&buffer, 99);
    printBuffer(&buffer);
    check(result == INT_MIN, "adding to a full buffer fails (returns INT_MIN)");
    check(contains(&buffer, 10) == 10, "first element (10) is still in the buffer, nothing overwritten");
}

static void blackBox5(void)
{
    printf("\nBlack box 5: repeat test 1 BUFFER_SIZE+1 times\n");
    reset();
    int ok = 1;
    for (int i = 0; i < BUFFER_SIZE + 1; i++)
    {
        addElement(&buffer, 20 + i);
        if (removeHead(&buffer) != 20 + i)
        {
            ok = 0;
        }
    }
    printBuffer(&buffer);
    check(ok, "every removed element equals the added one, also after wrap-around");
}

static void blackBox6(void)
{
    printf("\nBlack box 6: contains() on empty buffer\n");
    reset();
    check(contains(&buffer, 5) == INT_MIN, "contains() returns INT_MIN");
}

static void blackBox7(void)
{
    printf("\nBlack box 7: add one element, check contains()\n");
    reset();
    addElement(&buffer, 42);
    printBuffer(&buffer);
    check(contains(&buffer, 42) == 42, "buffer contains the added value (42)");
}

static void blackBox8(void)
{
    printf("\nBlack box 8: add two elements, check contains() for the second\n");
    reset();
    addElement(&buffer, 1);
    addElement(&buffer, 2);
    printBuffer(&buffer);
    check(contains(&buffer, 2) == 2, "buffer contains the second value (2)");
}

static void blackBox9(void)
{
    printf("\nBlack box 9: add BUFFER_SIZE elements, check contains() for the last\n");
    reset();
    for (int i = 0; i < BUFFER_SIZE; i++)
    {
        addElement(&buffer, 30 + i);
    }
    printBuffer(&buffer);
    int last = 30 + BUFFER_SIZE - 1;
    check(contains(&buffer, last) == last, "buffer contains the last added value");
}

/* ===================== WHITE BOX TESTS ===================== */

static void whiteInit(void)
{
    printf("\nWhite box initCircularBuffer()\n");
    reset();
    printBuffer(&buffer);
    check(buffer.maxLength == BUFFER_SIZE, "maxLength == BUFFER_SIZE");
    check(buffer.head == 0, "head == 0");
    check(buffer.tail == 0, "tail == 0");
    check(buffer.count == 0, "count == 0 (empty)");
}

static void whiteAdd(void)
{
    printf("\nWhite box addElement(): empty buffer, element at the beginning of the array\n");
    reset();
    addElement(&buffer, 5);
    printBuffer(&buffer);
    check(bufferArray[0] == 5 && buffer.head == 0 && buffer.tail == 0, "data[0]=5, head=0, tail=0");

    printf("\nWhite box addElement(): empty buffer, element at another place (index 2)\n");
    reset();
    moveHeadTo(2);
    addElement(&buffer, 5);
    printBuffer(&buffer);
    check(bufferArray[2] == 5 && buffer.head == 2 && buffer.tail == 2, "data[2]=5, head=2, tail=2");

    printf("\nWhite box addElement(): one element, head = tail = 0\n");
    reset();
    addElement(&buffer, 1);
    addElement(&buffer, 2);
    printBuffer(&buffer);
    check(bufferArray[1] == 2 && buffer.head == 0 && buffer.tail == 1, "data[1]=2, head=0, tail=1");

    printf("\nWhite box addElement(): one element at the last index (tail wraps to 0)\n");
    reset();
    moveHeadTo(BUFFER_SIZE - 1);
    addElement(&buffer, 1);
    addElement(&buffer, 2);
    printBuffer(&buffer);
    check(bufferArray[0] == 2 && buffer.head == BUFFER_SIZE - 1 && buffer.tail == 0,
          "data[0]=2, head=last index, tail=0");

    printf("\nWhite box addElement(): BUFFER_SIZE-1 elements, head = 0 (no wrap)\n");
    reset();
    for (int i = 0; i < BUFFER_SIZE - 1; i++)
    {
        addElement(&buffer, i + 1);
    }
    addElement(&buffer, 99);
    printBuffer(&buffer);
    check(bufferArray[BUFFER_SIZE - 1] == 99 && buffer.head == 0 && buffer.tail == BUFFER_SIZE - 1,
          "last element at last index, head=0, tail=last index, buffer full");

    printf("\nWhite box addElement(): BUFFER_SIZE-1 elements, head = 2 (wrap)\n");
    reset();
    moveHeadTo(2);
    for (int i = 0; i < BUFFER_SIZE - 1; i++)
    {
        addElement(&buffer, i + 1);
    }
    addElement(&buffer, 99);
    printBuffer(&buffer);
    check(bufferArray[1] == 99 && buffer.head == 2 && buffer.tail == 1,
          "last element at index 1, head=2, tail=1, buffer full");
}

static void whiteRemoveValue(void)
{
    printf("\nWhite box removeValue(): one element at index 0\n");
    reset();
    addElement(&buffer, 4);
    check(removeValue(&buffer, 4) == 4, "returns the removed value");
    printBuffer(&buffer);
    check(buffer.count == 0 && buffer.head == buffer.tail, "buffer empty, head == tail");

    printf("\nWhite box removeValue(): one element at the last index\n");
    reset();
    moveHeadTo(BUFFER_SIZE - 1);
    addElement(&buffer, 4);
    check(removeValue(&buffer, 4) == 4, "returns the removed value");
    printBuffer(&buffer);
    check(buffer.count == 0 && buffer.head == buffer.tail, "buffer empty, head == tail");

    printf("\nWhite box removeValue(): one element, value not in buffer\n");
    reset();
    addElement(&buffer, 4);
    check(removeValue(&buffer, 8) == INT_MIN, "returns INT_MIN");
    check(buffer.count == 1 && contains(&buffer, 4) == 4, "element 4 is still in the buffer");

    printf("\nWhite box removeValue(): full buffer [1,2,3,4], remove element at head\n");
    reset();
    addElement(&buffer, 1); addElement(&buffer, 2); addElement(&buffer, 3); addElement(&buffer, 4);
    removeValue(&buffer, 1);
    printBuffer(&buffer);
    check(bufferArray[0] == 2 && bufferArray[1] == 3 && bufferArray[2] == 4 &&
          buffer.head == 0 && buffer.tail == 2 && buffer.count == 3, "[2,3,4] at index 0-2, head=0, tail=2");

    printf("\nWhite box removeValue(): full buffer [1,2,3,4], remove element at tail\n");
    reset();
    addElement(&buffer, 1); addElement(&buffer, 2); addElement(&buffer, 3); addElement(&buffer, 4);
    removeValue(&buffer, 4);
    printBuffer(&buffer);
    check(buffer.count == 3 && buffer.head == 0 && buffer.tail == 2 && contains(&buffer, 4) == INT_MIN,
          "[1,2,3], head=0, tail moved back to 2");

    printf("\nWhite box removeValue(): full buffer [1,2,3,4], remove element in the middle\n");
    reset();
    addElement(&buffer, 1); addElement(&buffer, 2); addElement(&buffer, 3); addElement(&buffer, 4);
    removeValue(&buffer, 2);
    printBuffer(&buffer);
    check(bufferArray[0] == 1 && bufferArray[1] == 3 && bufferArray[2] == 4 &&
          buffer.head == 0 && buffer.tail == 2, "[1,3,4], order kept, head=0, tail=2");

    printf("\nWhite box removeValue(): full buffer [7,1,7,2], several elements with the same value\n");
    reset();
    addElement(&buffer, 7); addElement(&buffer, 1); addElement(&buffer, 7); addElement(&buffer, 2);
    removeValue(&buffer, 7);
    printBuffer(&buffer);
    check(buffer.count == 2 && bufferArray[0] == 1 && bufferArray[1] == 2 && buffer.head == 0 && buffer.tail == 1,
          "all 7s removed, [1,2] left, head=0, tail=1");

    printf("\nWhite box removeValue(): full buffer that wraps around (head = 3)\n");
    reset();
    moveHeadTo(3);
    addElement(&buffer, 1); addElement(&buffer, 2); addElement(&buffer, 3); addElement(&buffer, 4); // index 3,0,1,2
    printBuffer(&buffer);
    removeValue(&buffer, 2);                                                                      // stored at index 0
    printBuffer(&buffer);
    check(bufferArray[3] == 1 && bufferArray[0] == 3 && bufferArray[1] == 4 &&
          buffer.head == 3 && buffer.tail == 1 && buffer.count == 3, "[1,3,4] from index 3 with wrap, head=3, tail=1");

    printf("\nWhite box removeValue(): empty buffer\n");
    reset();
    check(removeValue(&buffer, 1) == INT_MIN, "returns INT_MIN");
    check(buffer.head == 0 && buffer.tail == 0 && buffer.count == 0, "head and tail unchanged");
}

static void whiteRemoveHead(void)
{
    printf("\nWhite box removeHead(): one element at index 0\n");
    reset();
    addElement(&buffer, 1);
    check(removeHead(&buffer) == 1, "returns 1");
    printBuffer(&buffer);
    check(buffer.count == 0 && buffer.head == 1 && buffer.tail == 1, "empty, head=1, tail=1");

    printf("\nWhite box removeHead(): one element at the last index (head wraps to 0)\n");
    reset();
    moveHeadTo(BUFFER_SIZE - 1);
    addElement(&buffer, 1);
    check(removeHead(&buffer) == 1, "returns 1");
    printBuffer(&buffer);
    check(buffer.count == 0 && buffer.head == 0 && buffer.tail == 0, "empty, head=0, tail=0");

    printf("\nWhite box removeHead(): two elements, no wrap\n");
    reset();
    addElement(&buffer, 1); addElement(&buffer, 2);
    check(removeHead(&buffer) == 1, "returns 1");
    printBuffer(&buffer);
    check(buffer.head == 1 && buffer.tail == 1 && buffer.count == 1, "head=1, tail=1");

    printf("\nWhite box removeHead(): two elements across the end of the array\n");
    reset();
    moveHeadTo(BUFFER_SIZE - 1);
    addElement(&buffer, 1); addElement(&buffer, 2);                  // index last, 0
    check(removeHead(&buffer) == 1, "returns 1");
    printBuffer(&buffer);
    check(buffer.head == 0 && buffer.tail == 0 && buffer.count == 1, "head wrapped to 0, tail=0");

    printf("\nWhite box removeHead(): three elements, no wrap\n");
    reset();
    addElement(&buffer, 1); addElement(&buffer, 2); addElement(&buffer, 3);
    check(removeHead(&buffer) == 1, "returns 1");
    printBuffer(&buffer);
    check(buffer.head == 1 && buffer.tail == 2 && buffer.count == 2, "head=1, tail=2");

    printf("\nWhite box removeHead(): three elements across the end of the array\n");
    reset();
    moveHeadTo(BUFFER_SIZE - 2);
    addElement(&buffer, 1); addElement(&buffer, 2); addElement(&buffer, 3);  // index 3,4,0
    check(removeHead(&buffer) == 1, "returns 1");
    printBuffer(&buffer);
    check(buffer.head == BUFFER_SIZE - 1 && buffer.tail == 0 && buffer.count == 2, "head=last index, tail=0");

    printf("\nWhite box removeHead(): empty buffer, head = 0\n");
    reset();
    check(removeHead(&buffer) == INT_MIN, "returns INT_MIN");
    check(buffer.head == 0 && buffer.tail == 0, "head and tail unchanged");

    printf("\nWhite box removeHead(): empty buffer, head = 3\n");
    reset();
    moveHeadTo(3);
    check(removeHead(&buffer) == INT_MIN, "returns INT_MIN");
    check(buffer.head == 3 && buffer.tail == 3, "head and tail unchanged");
}

void app_main(void)
{
    bufferArray = (int *) malloc(BUFFER_SIZE * sizeof(int));

    vTaskDelay(2000 / portTICK_PERIOD_MS); // time to open the serial monitor

    printf("\n========== CIRCULAR BUFFER TESTS (BUFFER_SIZE = %d) ==========\n", BUFFER_SIZE);

    printf("\n---------- BLACK BOX TESTS ----------\n");
    blackBox1();
    blackBox2();
    blackBox3();
    blackBox4();
    blackBox5();
    blackBox6();
    blackBox7();
    blackBox8();
    blackBox9();

    printf("\n---------- WHITE BOX TESTS ----------\n");
    whiteInit();
    whiteAdd();
    whiteRemoveValue();
    whiteRemoveHead();

    printf("\n========== RESULT: %d passed, %d failed ==========\n", passed, failed);

    while (1)
    {
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}
