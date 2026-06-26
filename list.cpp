/*
 * list.cpp
 * Program for creating, filling, printing, and deleting a singly linked list.
 *
 * This program demonstrates basic operations with a singly linked list data structure
 * using dynamic memory allocation in C++. It features safe input reading via scanf_s,
 * safe pointer handling with nullptr, and complete memory cleanup to prevent leaks.
 *
 * 
 * 26.06.2026
 */

#define Scanf scanf_s
#include <cstdio>

/*
 * Each node contains an integer data payload and a pointer to the next node
 * in the sequence. The alias 'List' is provided for cleaner C-style declarations.
 */
typedef struct List {
	int data;     /* The integer data value stored in this node. */
	List* tail;   /* Pointer to the next node(tail) in the linked list, or nullptr if it's the last node. */
} List;

/*
 * Creates a singly linked list of a specified length.
 *
 * Loops through the given length to allocate memory for each node
 * using the 'new' operator. Elements are linked in reverse order
 * (from the last created to the first), meaning the function returns
 * the head of the list which points to the subsequent elements.
 *
 * Param[in]: length The number of elements to create in the list.
 * Return: List* Pointer to the first element (head) of the created list.
 * Calls: createList(5);
 */
List* createList(int length) {
	List* current = nullptr; // Pointer to the currently created node
	List* next = nullptr;    // Pointer to the node created in the previous step
	for (int idx = 0; idx < length; idx++) { // Loop to create exactly 'length' nodes
		current = new List;                  // Dynamically allocate memory for a new node
		(*current).tail = next;              // Link the new node to the previously created node
		next = current;                      // Update 'next' to point to the current node for the next step
	}
	return current; // Return the pointer to the last created node (head of the list)
}

/*
 * Fills the data fields of the list elements from standard input.
 *
 * Iterates through the linked list starting from the provided head pointer.
 * On each iteration, it uses the secure 'scanf_s' macro to read an integer
 * from the console and stores it directly into the current node's data field.
 *
 * Param[in]: list Pointer to the first element of the list to be filled.
 * Calls: fillList(list);
 */
void fillList(List* list) {
	List* current = list; // Start traversing from the head of the list
	while (current != nullptr) { // Loop until the end of the list is reached
		Scanf("%d", &(*current).data); // Read an integer from input and store it in the current node
		current = (*current).tail;     // Move to the next node in the list
	}
}

/*
 * Prints the data fields of all list elements to standard output.
 *
 * Traverses the linked list from the head to the end. For each node,
 * it extracts the integer value from the data field and prints it to the
 * console followed by a space, using standard formatted output.
 *
 * Param[in]: list Pointer to the first element of the list to be printed.
 * Calls: printList(list);
 */
void printList(List* list) {
	List* current = list; // Start traversing from the head of the list
	while (current != nullptr) { // Loop until the end of the list is reached
		printf("%d ", (*current).data); // Print the data value of the current node
		current = (*current).tail;      // Move to the next node in the list
	}
}

/*
 * Safely deletes the entire linked list and deallocates memory.
 *
 * Traverses the list and frees the dynamically allocated memory for each node
 * using the 'delete' operator. It uses a double pointer to safely modify
 * the original head pointer in the calling function, setting it to 'nullptr'
 * to prevent dangling pointer errors.
 *
 * Param[in,out]: head Double pointer to the head of the list to be deleted and nulled.
 * Calls: deleteList(&list);
 */
void deleteList(List** head) {
	if (head == nullptr) return; // Guard clause to handle null pointer to head
	List* current = *head; // Dereference to get the actual pointer to the first node
	while (current != nullptr) { // Loop through each node until the list is empty
		List* nextToFree = (*current).tail; // Temporarily save the address of the next node
		delete current;                     // Deallocate memory of the current node
		current = nextToFree;               // Move to the saved next node
	}
	*head = nullptr; // Set the original pointer in main to nullptr for safety
}

int main() {
	List* list = createList(5); // Create a linked list with 5 nodes
	fillList(list);             // Populate the list with user input values
	printList(list);            // Output the list values to the console
	deleteList(&list);          // Free all allocated memory and nullify the pointer
	return (0);                 // Signal successful program execution
}
