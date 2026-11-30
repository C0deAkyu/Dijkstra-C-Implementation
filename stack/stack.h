#ifndef STACK_H
#define STACK_H

/* =============== Stack Implementation =====================
 * Stack* CreateNewStack(unsigned int capacity); // Returns a Stack* to the newly allocated stack of size: 4
 * 						 // * capactiy.
 * unsigned int GetStackCapacity(Stack* stack); // Returns the capacity of the referenced stack.
 * unsigned int GetStackSize(Stack* stack); // Returns the current size of the referenced stack
 * struct StackNode* GetStackPointer(Stack* stack); // Returns the pointer to the referenced stack pointer, the top
 * 						   // of the stack.
 *
 * void StackPush(Stack* stack, int newValue); // Appends a new value on the top of the stack and updates the stack
 * 					       // pointer and stack size. If the size exceeds the capactiy, memory
 *                                             // is reallocated with double the capacity.
 * void StackPop(Stack* stack); // Removes the top element of the referenced stack, updating its size and stack
 * 				// pointer.
 *
 * void FreeStack(Stack* stack); // Frees all occupied memory of the referenced stack and sets the pointer to NULL.
 * ==========================================================
*/

#define RUN_TIME_ERROR_FAILED_ALLOC "Runtime Error: Failed to allocate memory to new address :("
#define RUN_TIME_ERROR_NULL_POINTER_REFERENCE "Runtime Error: Invalid reference to memory address. Pointer is NULL"
#define INVALID_STACK_CAPACITY_EXCEPTION "Invalid stack capacity. Size must be greater then 0. Stack creation aborted"
#define EMPTY_STACK_EXCEPTION "Invalid PopStack(Stack* stack) operation. Stack is empty!"

struct GraphNode {
	struct GraphNode* connectedGraphNodes[10];
	int connectedPathCosts[10];

	int nodeArrayIndexPointer; // Keeps the first free element in the connection arrays
	int connectionArraySize; // Stores the number of occupied array elements, this is just to prevent
				 // unessacary itterations :P

	char nodeLetter;
	bool isOriginNode;
	int nodeIndex; // Used to identify the vertex in the graph container array

	// Dijkstra traversal data
		
	int currentDistance; // The current best distance from the starting node
	short currentState; // 0 -> Unvisited, 1 -> Frontier, 2 -> Visited
	struct GraphNode* currentOriginGraphNode;
};

struct StackNode{
	struct GraphNode* currentHoldingGraphNode;
	struct StackNode* nextStackNode;
};
typedef struct {
	unsigned int _capacity;
	unsigned int _size;
	struct StackNode* _stackPointer;
}Stack;

Stack* CreateNewStack(unsigned int capacity);

unsigned int GetStackCapacity(Stack* stack);
unsigned int GetStackSize(Stack* stack);
struct StackNode* GetStackPointer(Stack* stack);
struct GraphNode* GetStackTop(Stack* stack);

void StackPush(Stack* stack, struct GraphNode* newGraphNode);
void StackPop(Stack* stack);

void FreeStack(Stack* stack);

#endif
