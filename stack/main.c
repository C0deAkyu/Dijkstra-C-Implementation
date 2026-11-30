#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "stack.h"


Stack* CreateNewStack(unsigned int capacity){
	if(capacity < 1) {printf("\n%s\n", INVALID_STACK_CAPACITY_EXCEPTION); return NULL;}
	Stack* newStack = (Stack*)malloc(sizeof(int) * capacity);
	if(newStack == NULL) {printf("\n%s\n", RUN_TIME_ERROR_FAILED_ALLOC); return NULL;}

	newStack->_capacity = capacity;
	newStack->_size = 0;

	newStack->_stackPointer = NULL;
}

unsigned int GetStackCapacity(Stack* stack) {
	if(stack == NULL) {printf("\n%s\n", RUN_TIME_ERROR_NULL_POINTER_REFERENCE); return 0;}
       	return stack->_capacity;
}
unsigned int GetStackSize(Stack* stack) {
	if(stack == NULL) {printf("\n%s\n", RUN_TIME_ERROR_NULL_POINTER_REFERENCE); return 0;}
	return stack->_size;
}

struct StackNode* GetStackPointer(Stack* stack) {
	if(stack == NULL) {printf("\n%s\n", RUN_TIME_ERROR_NULL_POINTER_REFERENCE); return 0;}
	return stack->_stackPointer;
}
struct GraphNode* GetStackTop(Stack* stack) {
	if(stack == NULL) {printf("\n%s\n", RUN_TIME_ERROR_NULL_POINTER_REFERENCE); return 0;}
	return stack->_stackPointer->currentHoldingGraphNode;
}

void StackPush(Stack* stack, struct GraphNode* newGraphNode) {
	if(stack == NULL) {printf("\n%s\n", RUN_TIME_ERROR_NULL_POINTER_REFERENCE); return;}

	if(stack->_size == stack->_capacity) {
		Stack* newStack = (Stack*)realloc(stack, sizeof(int) * stack->_capacity * 2);
		stack = newStack;
		stack->_capacity *= 2;
	}

	struct StackNode* newStackNode = (struct StackNode*) malloc(sizeof(int));
	newStackNode->currentHoldingGraphNode = newGraphNode;
	newStackNode->nextStackNode = stack->_stackPointer;
	stack->_stackPointer = newStackNode;

	stack->_size++;
}

void StackPop(Stack* stack) {
	if(stack == NULL) {printf("\n%s\n", RUN_TIME_ERROR_NULL_POINTER_REFERENCE); return;}
	if(stack->_size == 0) {printf("\n%s\n", EMPTY_STACK_EXCEPTION); return;}

	struct StackNode* currentTop = stack->_stackPointer;
        stack->_stackPointer = currentTop->nextStackNode;
	free(currentTop);
	
	stack->_size--;	
}

void FreeStack(Stack* stack){
	while(stack->_size > 0){
		struct StackNode* currentNode = GetStackPointer(stack);
		struct StackNode* nextNode = currentNode->nextStackNode;

		StackPop(stack);
		stack->_size--;
	}

	free(stack);
}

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
