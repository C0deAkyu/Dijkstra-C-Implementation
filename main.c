#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "stack/main.c"

#define ARRAY_SIZE(arr) sizeof(arr)/sizeof(arr[0])

int returnPathSize = -1; // Yes it needs to be global because C is shit

// Graph Node Implementation is in stack header

struct GraphNode* CreateNewGraphNode(char nodeLetter, bool isOriginNode){
	struct GraphNode* newGraphNode = (struct GraphNode*)malloc(sizeof(struct GraphNode));

	newGraphNode->nodeLetter = nodeLetter;
	newGraphNode->isOriginNode = isOriginNode;
	newGraphNode->currentDistance = isOriginNode ? 0 : -1;
	newGraphNode->currentState = 0;
	
	newGraphNode->nodeArrayIndexPointer = 0;
	newGraphNode->connectionArraySize = 0;

	newGraphNode->currentOriginGraphNode = NULL;

	return newGraphNode;
}

// THIS CREATES A MONODIRECTIONAL EDGE, IF YOU WANT THE CONNECTION TO BE BIDIRECTION, CALL THIS TWICE ON SWAPPED NODES
void AddNewGraphNodeConnection(struct GraphNode* originGraphNode, struct GraphNode* targetGraphNode, int pathCost){
	if(originGraphNode == NULL || targetGraphNode == NULL) {printf("\n%s\n", RUN_TIME_ERROR_NULL_POINTER_REFERENCE);
								return;}
	if(originGraphNode->nodeArrayIndexPointer == 10) {
		printf("Node Connected edges maxxed! Aborting edge creation");
		return;
	}

	originGraphNode->connectedGraphNodes[originGraphNode->nodeArrayIndexPointer] = targetGraphNode;
	originGraphNode->connectedPathCosts[originGraphNode->nodeArrayIndexPointer] = pathCost;

	originGraphNode->nodeArrayIndexPointer++;
	originGraphNode->connectionArraySize++;

	return;	
}

// Make sure the first node in the graph is the desired starting node
struct GraphNode** PreformDijkstra(struct GraphNode* graphContainer[], int numberOfNodes, char targetLetter){
	if(numberOfNodes <= 0) return NULL;
	Stack* frontierStack = CreateNewStack(numberOfNodes);
	StackPush(frontierStack, graphContainer[0]);

	while(GetStackSize(frontierStack) > 0){
		struct GraphNode* currentGraphNode = GetStackTop(frontierStack);
		if(currentGraphNode == NULL) {printf("\n%s\n", RUN_TIME_ERROR_NULL_POINTER_REFERENCE); return NULL;}

		StackPop(frontierStack);
		for(int i = 0; i < currentGraphNode->connectionArraySize; i++){
			struct GraphNode* connectedGraphNode = currentGraphNode->connectedGraphNodes[i];
			//printf("PARENT NODE: %c CHILD NODE: %c\n",currentGraphNode->nodeLetter, connectedGraphNode->nodeLetter);	

			if(currentGraphNode->currentOriginGraphNode == connectedGraphNode) {continue;}
			int distance = currentGraphNode->currentDistance + currentGraphNode->connectedPathCosts[i];

			if(connectedGraphNode->currentDistance > distance || connectedGraphNode->currentDistance==-1) {
				connectedGraphNode->currentDistance = distance;
				//printf("DIST: %i\n", distance);
				connectedGraphNode->currentOriginGraphNode = currentGraphNode;
				StackPush(frontierStack, connectedGraphNode);
			}
			//StackPush(frontierStack, connectedGraphNode);
		}

	}	
	// Parsing shortest path
	
	struct GraphNode* endNode = graphContainer[0];

	
	for(int n = 0; n < numberOfNodes; n++){ // Retriveing goal node
		if(graphContainer[n]->nodeLetter == targetLetter){
			endNode = graphContainer[n];
			break;	
		}
	}

	Stack* returnStack = CreateNewStack(numberOfNodes);
	StackPush(returnStack, endNode);
	//printf("Pushing %c\n", endNode->nodeLetter);	

	while(endNode->nodeLetter != graphContainer[0]->nodeLetter){
		//printf("End NODE: %c\n", endNode->currentOriginGraphNode->nodeLetter);
		endNode = endNode->currentOriginGraphNode;
		StackPush(returnStack, endNode);
		//printf("Pushing %c\n", endNode->nodeLetter);	
	}


	struct GraphNode** returnPath = (struct GraphNode**)malloc(sizeof(struct GraphNode*) * GetStackSize(returnStack));

	int k = 0;
	returnPathSize = GetStackSize(returnStack);
	while(GetStackSize(returnStack) > 0){
		returnPath[k] = GetStackTop(returnStack);
		StackPop(returnStack);
		k++;
	}
	return returnPath;	
}

// This is a linear search method so it's quite slow but for graphs of size around 10-20 then it's fine
struct GraphNode* GetGraphNodeFromChar(struct GraphNode** graphContainer, char nodeCharacter, int containerSize) {
	for(int i = 0; i < containerSize; ++i){
		if(graphContainer[i]->nodeLetter == nodeCharacter) return graphContainer[i];
	}
	printf("Node %c not present in graph!", nodeCharacter);
	return NULL;
}




int main(){

	// INPUT PARAMETERS
	
	const int graphSize = 10;
	char targetNodeLetter;

	// Fetching Graph Data
	
	FILE* dataFile;
	char* filePath[50];
	*filePath = "./testData.txt";

	printf("Loading File: %s\n", *filePath);

	dataFile = fopen(*filePath, "r");

	if(dataFile == NULL) {
		printf("Failed To Open Graph Data File %s\nAborting Program! :(", *filePath);
		return 1;
	}

	printf("Loading [OK]\n\n");

	char fileData[500];

	// Parsing Graph Data
	
	printf("Parsing File Data...\n");

	int numberOfNodes = 0;
	char currentNodeLetter = '*';
	int graphIndex = 0;

	struct GraphNode* graphContainer[graphSize];

	while(fgets(fileData, 500, dataFile)){ // Reading new line
		if(fileData[0] == '\0' || fileData[0] == ' ' || fileData[0] == '\n') continue;
		char nodeLetter = fileData[0];
		
		if(nodeLetter != currentNodeLetter){
			currentNodeLetter = nodeLetter;

			struct GraphNode* newGraphNode = CreateNewGraphNode(nodeLetter, graphIndex==0);
			graphContainer[graphIndex] = newGraphNode;
			//printf("Adding new node: %c\n", graphContainer[graphIndex]->nodeLetter);
			graphIndex++;	
		}
	}

	currentNodeLetter = '*';
	rewind(dataFile);

	while(fgets(fileData, 500, dataFile)){ // Reading new line
		if(fileData[0] == '\0' || fileData[0] == ' ' || fileData[0] == '\n') continue;
		char nodeLetter = fileData[0];

		int graphDistance;
		char distanceData[2];
		distanceData[0] = fileData[2];
		distanceData[1] = fileData[3];
		sscanf(distanceData, "%d", &graphDistance);

		char endNodeLetter = fileData[5];

		//printf("Adding new Connection\n %c -> %c\n",
		//	       	GetGraphNodeFromChar(graphContainer, nodeLetter, graphSize)->nodeLetter,
		//		GetGraphNodeFromChar(graphContainer, endNodeLetter, graphSize)->nodeLetter);

		AddNewGraphNodeConnection(
				GetGraphNodeFromChar(graphContainer, nodeLetter, graphSize),
				GetGraphNodeFromChar(graphContainer, endNodeLetter, graphSize),
				graphDistance);	

		
	}

	printf("Parsing [OK]\n\n");	
	fclose(dataFile);

	printf("Enter Target Node Letter: \n");
	scanf("%c", &targetNodeLetter);
	
	// Dijskstra setup
	
	printf("Preforming Dijkstra Search...\n");

	struct GraphNode** finalPath = PreformDijkstra(graphContainer, graphSize, targetNodeLetter);
		
	if(finalPath == NULL) {printf("Runtime Error when searching graph :(\n"); return 1;}
	printf("\nPath Found! :D\n");	
	printf("\n=========== Found Shortest Path ===========\n");
	char finalBuffer[returnPathSize*2 -1];
	int bufferPointer = 0;
	for(int n = 0; n < returnPathSize; n++){
		finalBuffer[bufferPointer] = finalPath[n]->nodeLetter;
		bufferPointer++;
		if(n == returnPathSize-1) {break;}
		finalBuffer[bufferPointer] = '>';
		bufferPointer++;
	}
	finalBuffer[returnPathSize*2 -1] = '\0';

	printf("%s\n", finalBuffer);

	printf("Final Distance: \n%i\n", finalPath[returnPathSize-1]->currentDistance);
	printf("===========================================\n\n");
	
	return 0;
}
