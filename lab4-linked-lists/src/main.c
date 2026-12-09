#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"

#include "single_linked_list.h"
#include "double_linked_list.h"

/*
 * Lab 4 tests.
 *
 * Every test starts with a comment that says:
 *   WHAT     - the behaviour that is tested
 *   WHY      - why the test is important
 *   EXPECTED - the expected result / output
 *
 * Each check prints PASS or FAIL, and a summary is printed at the end.
 */

static int passed = 0;
static int failed = 0;

static void check(int condition, const char *description)
{
  if (condition) {
    printf("  PASS: %s\n", description);
    passed++;
  } else {
    printf("  FAIL: %s\n", description);
    failed++;
  }
}

/* ===================== HELPERS: SINGLE LINKED LIST ===================== */

static void printSingle(struct singleLinkedList* list)
{
  printf("  Single list: ");
  struct singleLinkedListElement* current = list->first;
  while (current != NULL) {
    printf("%d ", current->data);
    current = current->next;
  }
  printf("\n");
}

static int countSingle(struct singleLinkedList* list)
{
  int count = 0;
  struct singleLinkedListElement* current = list->first;
  while (current != NULL) {
    count++;
    current = current->next;
  }
  return count;
}

/* White box check: the list is sorted, no element points to itself,
   and it has the expected number of elements. */
static int verifySingleLinkedList(struct singleLinkedList* list, int expectedCount)
{
  struct singleLinkedListElement* current = list->first;
  while (current != NULL) {
    if (current->next == current) {
      return 0;                                   // points to itself
    }
    if (current->next != NULL && current->data > current->next->data) {
      return 0;                                   // not sorted
    }
    current = current->next;
  }
  return countSingle(list) == expectedCount;
}

/* Removes all elements so that no memory is left allocated. */
static void clearSingle(struct singleLinkedList* list)
{
  while (removeFirstElementSingleLinkedList(list) != INT_MIN) {
  }
}

/* ===================== HELPERS: DOUBLE LINKED LIST ===================== */

static void printDouble(struct doubleLinkedList* list)
{
  printf("  Double list: ");
  struct doubleLinkedListElement* current = list->first;
  while (current != NULL) {
    printf("%d ", current->data);
    current = current->next;
  }
  printf("\n");
}

static int countDouble(struct doubleLinkedList* list)
{
  int count = 0;
  struct doubleLinkedListElement* current = list->first;
  while (current != NULL) {
    count++;
    current = current->next;
  }
  return count;
}

/* White box check: sorted, first->previous and last->next are NULL,
   current->next->previous == current for all elements, no element
   points to itself, walking backwards gives the same number of elements,
   and it has the expected number of elements. */
static int verifyDoubleLinkedList(struct doubleLinkedList* list, int expectedCount)
{
  if (list->first == NULL || list->last == NULL) {
    return list->first == NULL && list->last == NULL && expectedCount == 0;
  }
  if (list->first->previous != NULL || list->last->next != NULL) {
    return 0;
  }

  struct doubleLinkedListElement* current = list->first;
  while (current != NULL) {
    if (current->next == current || current->previous == current) {
      return 0;                                   // points to itself
    }
    if (current->next != NULL) {
      if (current->next->previous != current) {
        return 0;                                 // broken previous pointer
      }
      if (current->data > current->next->data) {
        return 0;                                 // not sorted
      }
    } else if (current != list->last) {
      return 0;                                   // last pointer is wrong
    }
    current = current->next;
  }

  int backwards = 0;
  current = list->last;
  while (current != NULL) {
    backwards++;
    current = current->previous;
  }

  return countDouble(list) == expectedCount && backwards == expectedCount;
}

static void clearDouble(struct doubleLinkedList* list)
{
  while (removeFirstElementDoubleLinkedList(list) != INT_MIN) {
  }
}

/* ===================== TESTS: SINGLE LINKED LIST ===================== */

static void testSingle(void)
{
  struct singleLinkedList list;

  printf("\n---------- SINGLE LINKED LIST ----------\n");

  /* Test S1
     WHAT: initSingleLinkedList() creates an empty list.
     WHY: every other function depends on starting from a correct empty list.
     EXPECTED: list.first == NULL. */
  printf("\nS1: init gives an empty list\n");
  initSingleLinkedList(&list);
  printSingle(&list);
  check(list.first == NULL, "first == NULL after init");

  /* Test S2
     WHAT: addElement inserts the values 3, 1, 4, 2 in sorted order.
     WHY: the main requirement is that the list is always sorted.
     EXPECTED: 3 / 1 3 / 1 3 4 / 1 2 3 4 */
  printf("\nS2: add 3, 1, 4, 2 (print after each)\n");
  check(addElementSingleLinkedList(&list, 3) == 3, "add 3 returns 3");
  printSingle(&list);
  check(addElementSingleLinkedList(&list, 1) == 1, "add 1 returns 1");
  printSingle(&list);
  check(addElementSingleLinkedList(&list, 4) == 4, "add 4 returns 4");
  printSingle(&list);
  check(addElementSingleLinkedList(&list, 2) == 2, "add 2 returns 2");
  printSingle(&list);
  check(verifySingleLinkedList(&list, 4), "list is 1 2 3 4, sorted, 4 elements");

  /* Test S3
     WHAT: removeFirst and removeLast remove and return the correct elements.
     WHY: removing must take the smallest / largest value and keep the rest sorted.
     EXPECTED: removeFirst returns 1, removeLast returns 4, list is 2 3. */
  printf("\nS3: removeFirst and removeLast on 1 2 3 4\n");
  check(removeFirstElementSingleLinkedList(&list) == 1, "removeFirst returns 1");
  printSingle(&list);
  check(removeLastElementSingleLinkedList(&list) == 4, "removeLast returns 4");
  printSingle(&list);
  check(verifySingleLinkedList(&list, 2), "list is 2 3, sorted, 2 elements");

  /* Test S4
     WHAT: lists with two and one elements.
     WHY: short lists are special cases (first is also last).
     EXPECTED: removeLast on 2 3 returns 3, then removeLast on 2 returns 2, list empty. */
  printf("\nS4: two elements, then one element\n");
  check(removeLastElementSingleLinkedList(&list) == 3, "removeLast on [2 3] returns 3");
  printSingle(&list);
  check(verifySingleLinkedList(&list, 1), "one element left");
  check(removeLastElementSingleLinkedList(&list) == 2, "removeLast on the only element returns 2");
  check(list.first == NULL, "list is empty, first == NULL");

  /* Test S5
     WHAT: removing from an empty list.
     WHY: must not crash and must return the sentinel value.
     EXPECTED: both functions return INT_MIN. */
  printf("\nS5: remove from empty list\n");
  check(removeFirstElementSingleLinkedList(&list) == INT_MIN, "removeFirst returns INT_MIN");
  check(removeLastElementSingleLinkedList(&list) == INT_MIN, "removeLast returns INT_MIN");

  /* Test S6
     WHAT: removing the only element with removeFirst.
     WHY: first must become NULL again.
     EXPECTED: returns 7 and the list is empty. */
  printf("\nS6: removeFirst on the only element\n");
  addElementSingleLinkedList(&list, 7);
  check(removeFirstElementSingleLinkedList(&list) == 7, "returns 7");
  check(list.first == NULL, "list is empty");

  /* Test S7
     WHAT: inserting duplicate values.
     WHY: the header says duplicates should be added.
     EXPECTED: add 2, 2, 1, 2 gives 1 2 2 2. */
  printf("\nS7: duplicates\n");
  addElementSingleLinkedList(&list, 2);
  addElementSingleLinkedList(&list, 2);
  addElementSingleLinkedList(&list, 1);
  addElementSingleLinkedList(&list, 2);
  printSingle(&list);
  check(verifySingleLinkedList(&list, 4), "1 2 2 2, all duplicates kept, sorted");
  clearSingle(&list);

  /* Test S8
     WHAT: inserting at the beginning and at the end.
     WHY: these are the two edge positions in the list.
     EXPECTED: 5 10 15, add 1 -> first is 1, add 20 -> last is 20. */
  printf("\nS8: insert at the beginning and at the end\n");
  addElementSingleLinkedList(&list, 10);
  addElementSingleLinkedList(&list, 5);
  addElementSingleLinkedList(&list, 15);
  addElementSingleLinkedList(&list, 1);
  addElementSingleLinkedList(&list, 20);
  printSingle(&list);
  check(list.first->data == 1, "1 is first");
  check(verifySingleLinkedList(&list, 5), "1 5 10 15 20, sorted, 5 elements");
  check(removeLastElementSingleLinkedList(&list) == 20, "20 is last");
  clearSingle(&list);

  /* Test S9 (white box)
     WHAT: structure after a mixed sequence of operations.
     WHY: number of elements must equal inserted minus removed, no broken pointers.
     EXPECTED: 6 inserted - 2 removed = 4 elements, sorted. */
  printf("\nS9: structure after mixed operations\n");
  addElementSingleLinkedList(&list, 8);
  addElementSingleLinkedList(&list, -3);
  addElementSingleLinkedList(&list, 0);
  removeFirstElementSingleLinkedList(&list);
  addElementSingleLinkedList(&list, 8);
  addElementSingleLinkedList(&list, 5);
  addElementSingleLinkedList(&list, 12);
  removeLastElementSingleLinkedList(&list);
  printSingle(&list);
  check(verifySingleLinkedList(&list, 4), "4 elements (6 added - 2 removed), sorted, no broken pointers");
  clearSingle(&list);

  /* Test S10 (stress)
     WHAT: 150 random inserts and 75 removes in random order (first or last), then remove everything.
     WHY: checks that the list stays sorted with many elements and that all memory is freed.
     EXPECTED: always sorted, correct count, empty at the end, free heap back to the start value. */
  printf("\nS10: stress test with 150 random values\n");
  size_t heapBefore = esp_get_free_heap_size();
  int count = 0;
  int alwaysOk = 1;
  for (int i = 0; i < 150; i++) {
    addElementSingleLinkedList(&list, rand() % 1000);
    count++;
    if (!verifySingleLinkedList(&list, count)) alwaysOk = 0;
  }
  for (int i = 0; i < 75; i++) {
    if (rand() % 2 == 0) removeFirstElementSingleLinkedList(&list);   // random: first or last
    else removeLastElementSingleLinkedList(&list);
    count--;
    if (!verifySingleLinkedList(&list, count)) alwaysOk = 0;
  }
  check(alwaysOk, "list sorted with correct count after every operation");
  clearSingle(&list);
  check(list.first == NULL, "list empty after removing everything");
  check(esp_get_free_heap_size() == heapBefore, "free heap same as before, no memory leak");
}

/* ===================== TESTS: DOUBLE LINKED LIST ===================== */

static void testDouble(void)
{
  struct doubleLinkedList list;

  printf("\n---------- DOUBLE LINKED LIST ----------\n");

  /* Test D1
     WHAT: initDoubleLinkedList() creates an empty list.
     WHY: every other function depends on starting from a correct empty list.
     EXPECTED: first == NULL and last == NULL. */
  printf("\nD1: init gives an empty list\n");
  initDoubleLinkedList(&list);
  printDouble(&list);
  check(list.first == NULL && list.last == NULL, "first == NULL and last == NULL");

  /* Test D2
     WHAT: addElement inserts 3, 1, 4, 2 in sorted order.
     WHY: the list must always be sorted and next/previous must match.
     EXPECTED: 3 / 1 3 / 1 3 4 / 1 2 3 4, first = 1, last = 4. */
  printf("\nD2: add 3, 1, 4, 2 (print after each)\n");
  check(addElementDoubleLinkedList(&list, 3) == 3, "add 3 returns 3");
  printDouble(&list);
  check(addElementDoubleLinkedList(&list, 1) == 1, "add 1 returns 1");
  printDouble(&list);
  check(addElementDoubleLinkedList(&list, 4) == 4, "add 4 returns 4");
  printDouble(&list);
  check(addElementDoubleLinkedList(&list, 2) == 2, "add 2 returns 2");
  printDouble(&list);
  check(verifyDoubleLinkedList(&list, 4), "1 2 3 4, sorted, next->previous correct");
  check(list.first->data == 1 && list.last->data == 4, "first = 1, last = 4");

  /* Test D3
     WHAT: removeFirst and removeLast remove and return the correct elements.
     WHY: both ends must be updated correctly, including the previous pointers.
     EXPECTED: removeFirst returns 1, removeLast returns 4, list is 2 3. */
  printf("\nD3: removeFirst and removeLast on 1 2 3 4\n");
  check(removeFirstElementDoubleLinkedList(&list) == 1, "removeFirst returns 1");
  printDouble(&list);
  check(removeLastElementDoubleLinkedList(&list) == 4, "removeLast returns 4");
  printDouble(&list);
  check(verifyDoubleLinkedList(&list, 2), "list is 2 3, structure correct");

  /* Test D4
     WHAT: lists with two and one elements.
     WHY: when one element is left, first and last must point to the same element.
     EXPECTED: removeLast returns 3, first == last, then removeFirst returns 2 and the list is empty. */
  printf("\nD4: two elements, then one element\n");
  check(removeLastElementDoubleLinkedList(&list) == 3, "removeLast on [2 3] returns 3");
  check(list.first == list.last && verifyDoubleLinkedList(&list, 1), "one element left, first == last");
  check(removeFirstElementDoubleLinkedList(&list) == 2, "removeFirst on the only element returns 2");
  check(list.first == NULL && list.last == NULL, "list is empty, first and last NULL");

  /* Test D5
     WHAT: removing from an empty list.
     WHY: must not crash and must return the sentinel value.
     EXPECTED: both functions return INT_MIN. */
  printf("\nD5: remove from empty list\n");
  check(removeFirstElementDoubleLinkedList(&list) == INT_MIN, "removeFirst returns INT_MIN");
  check(removeLastElementDoubleLinkedList(&list) == INT_MIN, "removeLast returns INT_MIN");

  /* Test D6
     WHAT: removing the only element with removeLast.
     WHY: both first and last must become NULL again.
     EXPECTED: returns 7, first and last NULL. */
  printf("\nD6: removeLast on the only element\n");
  addElementDoubleLinkedList(&list, 7);
  check(removeLastElementDoubleLinkedList(&list) == 7, "returns 7");
  check(list.first == NULL && list.last == NULL, "list is empty");

  /* Test D7
     WHAT: inserting duplicate values.
     WHY: the header says duplicates should be added.
     EXPECTED: add 2, 2, 1, 2 gives 1 2 2 2 with correct pointers. */
  printf("\nD7: duplicates\n");
  addElementDoubleLinkedList(&list, 2);
  addElementDoubleLinkedList(&list, 2);
  addElementDoubleLinkedList(&list, 1);
  addElementDoubleLinkedList(&list, 2);
  printDouble(&list);
  check(verifyDoubleLinkedList(&list, 4), "1 2 2 2, duplicates kept, structure correct");
  clearDouble(&list);

  /* Test D8
     WHAT: inserting at the beginning and at the end.
     WHY: first and last must be updated in these cases.
     EXPECTED: 1 5 10 15 20, first = 1, last = 20. */
  printf("\nD8: insert at the beginning and at the end\n");
  addElementDoubleLinkedList(&list, 10);
  addElementDoubleLinkedList(&list, 5);
  addElementDoubleLinkedList(&list, 15);
  addElementDoubleLinkedList(&list, 1);
  addElementDoubleLinkedList(&list, 20);
  printDouble(&list);
  check(list.first->data == 1 && list.last->data == 20, "first = 1, last = 20");
  check(verifyDoubleLinkedList(&list, 5), "sorted, 5 elements, structure correct");
  clearDouble(&list);

  /* Test D9 (white box)
     WHAT: structure after a mixed sequence of operations.
     WHY: count must equal inserted minus removed, next->previous must hold everywhere.
     EXPECTED: 6 inserted - 2 removed = 4 elements, structure correct. */
  printf("\nD9: structure after mixed operations\n");
  addElementDoubleLinkedList(&list, 8);
  addElementDoubleLinkedList(&list, -3);
  addElementDoubleLinkedList(&list, 0);
  removeFirstElementDoubleLinkedList(&list);
  addElementDoubleLinkedList(&list, 8);
  addElementDoubleLinkedList(&list, 5);
  addElementDoubleLinkedList(&list, 12);
  removeLastElementDoubleLinkedList(&list);
  printDouble(&list);
  check(verifyDoubleLinkedList(&list, 4), "4 elements (6 added - 2 removed), structure correct");
  clearDouble(&list);

  /* Test D10 (stress)
     WHAT: 150 random inserts and 75 removes in random order (first or last), then remove everything.
     WHY: checks sorting and pointers with many elements and that all memory is freed.
     EXPECTED: structure always correct, empty at the end, free heap back to the start value. */
  printf("\nD10: stress test with 150 random values\n");
  size_t heapBefore = esp_get_free_heap_size();
  int count = 0;
  int alwaysOk = 1;
  for (int i = 0; i < 150; i++) {
    addElementDoubleLinkedList(&list, rand() % 1000);
    count++;
    if (!verifyDoubleLinkedList(&list, count)) alwaysOk = 0;
  }
  for (int i = 0; i < 75; i++) {
    if (rand() % 2 == 0) removeFirstElementDoubleLinkedList(&list);   // random: first or last
    else removeLastElementDoubleLinkedList(&list);
    count--;
    if (!verifyDoubleLinkedList(&list, count)) alwaysOk = 0;
  }
  check(alwaysOk, "structure correct with right count after every operation");
  clearDouble(&list);
  check(list.first == NULL && list.last == NULL, "list empty after removing everything");
  check(esp_get_free_heap_size() == heapBefore, "free heap same as before, no memory leak");
}

void app_main() {
  vTaskDelay(pdMS_TO_TICKS(2000));   // time to open the serial monitor

  printf("\n========== LAB 4: LINKED LIST TESTS ==========\n");

  testSingle();
  testDouble();

  printf("\n========== RESULT: %d passed, %d failed ==========\n", passed, failed);

  while (1) {
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
