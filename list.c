/*
 * list.c
 * Program for creating, filling, printing, and deleting a singly linked list.
 *
 * This program demonstrates basic operations with a singly linked list data structure
 * using dynamic memory allocation in ANSI C. It features safe input reading via scanf_s,
 * safe pointer handling with NULL, and complete memory cleanup to prevent leaks.
 *
 *
 * 26.06.2026-29.06.2026
 */

#define Scanf scanf_s
#include <stdio.h>
#include <stdlib.h>

 /*
	* Each node contains an integer data payload and a pointer to the next node
	* in the sequence. The alias 'List' is provided for cleaner C-style declarations.
	*/
typedef struct List {
	int data;														 /* The integer data value stored in this node. */
	struct List* next;								   /* Pointer to the next node(tail) in the linked list, or NULL if it's the last node. */
} List;

/*
 * Calculates the total number of elements in the linked list.
 *
 * Traverses the list from the given head pointer to the end,
 * counting each node encountered.
 *
 * Param[in]: head Pointer to the first element of the list.
 * Return: unsigned The total number of nodes in the list.
 * Call: lengthList(list);
 */
unsigned lengthList(List* head) {
	unsigned length = 0;								/* Initialize counter */
	List* current = head;								/* Start from the head */
	while (current != NULL) {						/* Loop until the end of the list */
		length++;													/* Increment counter for each node */
		current = (*current).next;				/* Move to the next node */
	}
	return length;											/* Return the final count */
}



/*
 * Creates a singly linked list of a specified length.
 *
 * Loops through the given length to allocate memory for each node
 * using the 'malloc' function. Elements are linked in reverse order
 * (from the last created to the first), meaning the function returns
 * the head of the list which points to the subsequent elements.
 *
 * Param[in]: length The number of elements to create in the list.
 * Return: List* Pointer to the first element (head) of the created list.
 * Call: createList(5);
 */
List* createList(int length) {
	List* current = NULL;								 /* Pointer to the currently created node */
	List* next = NULL;									 /* Pointer to the node created in the previous step */
	int idx;
	for (idx = 0; idx < length; idx++) { /* Loop to create exactly 'length' nodes */
		current = (List*)malloc(sizeof(List)); /* Dynamically allocate memory for a new node */
		(*current).next = next;            /* Link the new node to the previously created node */
		next = current;                    /* Update 'next' to point to the current node for the next step */
	}
	return current; /* Return the pointer to the last created node (head of the list) */
}

/*
 * Fills the data fields of the list elements from standard input.
 *
 * Iterates through the linked list starting from the provided head pointer.
 * On each iteration, it uses the secure 'scanf_s' macro to read an integer
 * from the console and stores it directly into the current node's data field.
 *
 * Param[in]: list Pointer to the first element of the list to be filled.
 * Call: fillList(list);
 */
void fillList(List* list) {
	List* current = list;								 /* Start traversing from the head of the list */
	while (current != NULL) {						 /* Loop until the end of the list is reached */
		Scanf("%d", &(*current).data);		 /* Read an integer from input and store it in the current node */
		current = (*current).next;         /* Move to the next node in the list */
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
 * Call: printList(list);
 */
void printList(List* list) {
	List* current = list; /* Start traversing from the head of the list */
	while (current != NULL) { /* Loop until the end of the list is reached */
		printf("%d ", (*current).data); /* Print the data value of the current node */
		current = (*current).next;      /* Move to the next node in the list */
	}
	printf("\n");
}

/*
 * Safely deletes the entire linked list and deallocates memory.
 *
 * Traverses the list and frees the dynamically allocated memory for each node
 * using the 'free' function. It uses a double pointer to safely modify
 * the original head pointer in the calling function, setting it to 'NULL'
 * to prevent dangling pointer errors.
 *
 * Param[in,out]: head Double pointer to the head of the list to be deleted and nulled.
 * Call: deleteList(&list);
 */
void deleteList(List** head) {
	if (head == NULL) return; /* Guard clause to handle null pointer to head */
	List* current = *head; /* Dereference to get the actual pointer to the first node */
	while (current != NULL) { /* Loop through each node until the list is empty */
		List* nextToFree = (*current).next; /* Temporarily save the address of the next node */
		free(current);                     /* Deallocate memory of the current node */
		current = nextToFree;              /* Move to the saved next node */
	}
	*head = NULL; /* Set the original pointer in main to NULL for safety */
}

/*
 * Sorts the entire linked list in ascending order using Bubble Sort algorithm.
 *
 * Iterates through the list multiple times. In each pass, it compares
 * adjacent nodes and swaps their internal 'data' values if they are
 * out of order. Optimized with a 'swapped' flag to terminate early if sorted.
 *
 * Param[in] head Pointer to the first element of the list.
 * Call: sortList(list);
 */
void sortList(List* head) {
	int swapped;
	List* current;
	List* lastCheckNode = NULL;          /* Used to optimize bounds on each pass */
	if (head == NULL || (*head).next == NULL) { /* Checking for empty list or a list with a single element */
		return;
	}
	do {
		swapped = 0;
		current = head;
		while ((*current).next != lastCheckNode) { /* Traverse the list until the portion that is already sorted */
			List* nextNode = (*current).next; /* Create an explicit pointer to the next node to fix syntax and memory errors */
			if ((*current).data > (*nextNode).data) { /* Safe and readable data comparison */
				int temp = (*current).data;    /* Swap the data payload between adjacent nodes */
				(*current).data = (*nextNode).data;
				(*nextNode).data = temp;
				swapped = 1;									 /* Mark that a swap occurred */
			}
			current = (*current).next;
		}
		lastCheckNode = current;					 /* The last node analyzed is now in its definitive sorted position */
	} while (swapped);
}


/*
 * Finds and returns a pointer to the node at the specified index.
 *
 * Traverses the list from the head until it reaches the target index.
 *
 * Param[in]: head Pointer to the first element of the list.
 * Param[in]: targetIndex The zero-based index of the node to find (starts from 0).
 * Param[in]: dummy Unused parameter to match signature requirement.
 * Return: List* Pointer to the found node, or NULL if out of bounds.
 * Call: getItem(list, index - 1, 0);
 */
List* getItem(List* head, unsigned targetIndex, int dummy) {
	List* current = head;								/* Start traversing from the head */
	unsigned currentIndex = 0;					/* Initialize index tracker */
	while (current != NULL && currentIndex < targetIndex) { /* Traverse until target is reached */
		current = (*current).next;				/* Move to the next node */
		currentIndex++;										/* Increment current index */
	}
	return current;											/* Return the node at the target index */
}

/*
 * Inserts a new node with data at a specific index in the list.
 *
 * Checks if the index is valid (less than or equal to the list length).
 * Allocates memory using malloc, populates data, and links the node
 * either as the new head or after the node at (index - 1).
 *
 * Param[in,out] beg Double pointer to the head pointer of the list.
 * Param[in] index The zero-based index where the new node will be inserted.
 * Param[in] data The integer value to store in the new node.
 * Call: addItem(&list, 2, 99);
 */
void addItem(List** beg, unsigned index, int data) {
	List* newNode;
	List* prevItem;
	if (beg == NULL) return;
	if (index > lengthList(*beg)) {      /* Check index for bounds */
		printf("Error: Index %u is out of bounds (List length: %u).\n", index, lengthList(*beg));
		return;
	}
	newNode = (List*)malloc(sizeof(List)); /* Allocate memory for new element */
	if (newNode == NULL) return;         /* If memory is not allocated */
	(*newNode).data = data;
	/* Case 1: Insertion into origin (index 0) */
	if (!index) {
		(*newNode).next = *beg;
		*beg = newNode;
		return;
	}
	/* Case 2: Insetion into middle or tail */
	prevItem = getItem(*beg, index - 1, 0);
	if (prevItem != NULL) {
		(*newNode).next = (*prevItem).next;
		(*prevItem).next = newNode;
	}
}

/*
 * Deletes a node at a specific index from the list and frees its memory.
 *
 * Checks for out-of-bounds indices first. If the first node (index 0) is targeted,
 * it shifts the head pointer. Otherwise, it finds the preceding node, re-links
 * the list pointers to bypass the targeted node, and deletes it.
 *
 * Param[in,out] beg Double pointer to the head pointer of the list.
 * Param[in] index The zero-based index of the node to be deleted.
 * Calls deleteItem(&list, 2);
 */
void deleteItem(List** beg, unsigned index) {
	List* item; /* Helper pointer for list manipulation */
	if (beg == NULL || *beg == NULL) return;
	if (index >= lengthList(*beg)) {
		return;
	}
	/* Case 1: Removing the very first element (index == 0) */
	if (!index) {
		item = (**beg).next;               /* Save the reference to the second node */
		free(*beg);												 /* Free memory of the first node */
		*beg = item;											 
		return;             
	}
	/* Case 2: Removing any other element (index > 0) */
	item = getItem(*beg, index - 1, 0);
	if (item != NULL) {
		List* dItem = (*item).next;        /* Identify the target node to be deleted */
		if (dItem != NULL) {
			(*item).next = (*dItem).next;    /* Bypass the target node by re-linking pointers */
			free(dItem);                     /* Free memory of the deleted node */
		}
	}
}

/*
 * Executes comprehensive tests for all linked list operations.
 * Handles creation, console input, deletion by index, safe boundary insertion, bubble sorting, and memory cleanup verification.
 * Call: test();
 */
void test() {
	unsigned int targetLength = 5;
	List* list = createList(targetLength);
	printf("--- Step 1: Fill List ---\n");
	printf("Enter %u integers:\n", targetLength);
	fillList(list);
	printf("\n--- Step 2: Initial Print & Length ---\n");
	printf("Current List: ");
	printList(list);
	printf("List Length: %u\n", lengthList(list));
	
	printf("\n--- Step 3: Get Item Test ---\n"); 
	if (getItem(list, 3, 0) != NULL) { 
		printf("Element at index 3 is: [%d]\n", (getItem(list, 3, 0))->data); 
	} else { 
		printf("Element at index 3 does not exist.\n"); 
	}
	
	printf("\n--- Step 4: Delete Item Test ---\n"); 
	printf("Removing item at index 2...\n"); 
	deleteItem(&list, 2); 
	printf("List after deletion: "); 
	printList(list); 
	printf("New List Length: %u\n", lengthList(list));
	
	printf("\n--- Step 5: Add Item Test ---\n"); 
	printf("Trying to insert 999 at an out-of-bounds index 10...\n"); 
	addItem(&list, 10, 999); 
	printf("Inserting 55 into the middle at index 2...\n"); 
	addItem(&list, 2, 55); 
	printf("Inserting 11 at the beginning at index 0...\n"); 
	addItem(&list, 0, 11); printf("List after insertions: "); 
	printList(list);
	
	printf("\n--- Step 6: Bubble Sort Test ---\n"); 
	printf("Sorting the list in ascending order...\n"); 
	sortList(list); 
	printf("Final Sorted List: "); 
	printList(list);
	
	printf("\n--- Step 7: Delete Entire List ---\n"); 
	deleteList(&list); 
	if (list == NULL) { 
		printf("Memory successfully cleared. Head pointer is NULL.\n"); 
	}
}
int main() {
	test();
	return (0); 
}