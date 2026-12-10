#include <assert.h>
#include <stdio.h>

#include "../Student_Database_Management_System/utils/file_handler.h"
#include "../Student_Database_Management_System/utils/linked_list.h"

int main(void) {
    const char* test_file = "/tmp/student_database_test.bin";
    Student first = {"Ada", 101, 20, 95.5f};
    Student second = {"Grace", 102, 21, 98.0f};
    LinkedList* list = createLinkedList();

    assert(list != NULL);
    assert(insertNode(list, &first) == 1);
    assert(insertNode(list, &second) == 1);
    assert(findNode(list, 101) != NULL);
    assert(findNode(list, 999) == NULL);

    deleteNode(list, 101);
    assert(findNode(list, 101) == NULL);

    saveToFile(list, test_file);
    destroyLinkedList(list);

    list = loadFromFile(test_file);
    assert(list != NULL);
    assert(findNode(list, 102) != NULL);
    destroyLinkedList(list);
    remove(test_file);
    return 0;
}
