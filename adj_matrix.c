/**
 * FILE: ADJ_MATRIX.C
 * 
 * THIS FILE  CONTAINS EMPTY / DO-NOTHING IMPLEMENTATIONS
 * FOR THE FUNCTIONS REQUIRED FOR THE ADJACENCY MATRIX STRUCT. 
 *
 * DO NOT RENAME THESE FUNCTIONS OR CHANGE THEIR RETURN
 * TYPES OR INPUT PARAMETERS.
 *
 * YOU NEED TO COMPLETE THE IMPLEMENTATION OF THESE
 * FUNCTIONS. 
 *
 * THESE FUNCTIONS RECEIVE INPUT PARAMETERS THAT WILL
 * PROVIDE THEM WITH THE INFORMATION THEY REQUIRE. 
 *
 * THE FUNCTIONS RETURN VALUES TO REPRESENT SUCCESS, ERROR,
 * OR, IN SOME CASES, DATA THAT HAS TO BE RETURNED. THE CALLER 
 * OF THESE FUNCTIONS WILL EXPECT TO RECEIVE THESE RETURN VALUES 
 * IN ORDER TO VERIFY THE OUTCOME OF THE FUNCTION CALL. 
 *
 * IF THERE ARE ANY FUNCTIONS THAT YOU DON'T HAVE TIME TO 
 * IMPLEMENT, PLEASE LEAVE THE EMPTY / DO-NOTHING IMPLEMENTATION
 * FOR THEM IN THIS FILE, OTHERWISE YOUR PROGRAM WON'T COMPILE
 * WHEN IT IS FED INTO OUR TESTER PROGRAM.
 * 
 */

/** 
 * ### INCLUDES
 */
#include "my_malloc.h"          // gives access to memory allocation functions, including 'myMalloc'
#include <stdio.h>              // required for access to file input-output functions in C
#include "adj_matrix.h"         // required, to include the Adjacency Matrix data structures and function declarations
                                // that are being implemented in this file
#include <stdbool.h>            // required, to include the definition of the 
#include "core_definitions.h"


/** #### FUNCTION IMPLEMENTATIONS ## */

/**
 * Create a new, empty Adjacency Matrix, returning a pointer to the newly 
 * allocated matrix OR a value of NULL in the event of error. Ensure that 
 * the matrix is initialised to the defaultEdgeValue provided.
 * 
 * Remember to use myMalloc() to allocate memory instead of malloc(). 
 * In the event of memory allocation errors, return a value of NULL
 * for this function instead of the usual MEMORY_ALLOCATION_ERROR
 *
 */
AdjacencyMatrix* createAdjacencyMatrix(int defaultEdgeValue)
{
    //edge value must be >= -1 and < 9999999
    if (defaultEdgeValue < -1 || defaultEdgeValue > VERY_LARGE_NUMBER) {
        return NULL;
    }
    //allocate space using myMalloc
    AdjacencyMatrix *pMatrix = (AdjacencyMatrix*)myMalloc(sizeof(AdjacencyMatrix));

    //if error allocating space return null
    if (pMatrix == NULL){
        return NULL;
    }

    //create 10x10 matrix with defaultEdgeValue for every space
    for (int i = 0; i < NUMBER_OF_VERTICES; i++) {
        for (int j = 0; j < NUMBER_OF_VERTICES; j++) {
            pMatrix->matrix[i][j] = defaultEdgeValue;
        }
    }

    return pMatrix;
}

/**
 * Add a new edge into an Adjacency Matrix using the details given
 * e.g., source node (src), destination node (dest), and weight
 * of the edge.
 * 
 * The function should return SUCCESS or a relevant error code.
 */
int addEdge(AdjacencyMatrix *pMatrix, int src, int dest, int weight)
{
    //if pointer is null return invalid (OR SHOULD IT RETURN NULL?)
    if (pMatrix == NULL){
        return INVALID_INPUT_PARAMETER;
    }
    if (src < 0 || src > NUMBER_OF_VERTICES){
        //if the src input is invalid
        return INVALID_INPUT_PARAMETER;
    }

    if (dest < 0 || dest > NUMBER_OF_VERTICES){
        //if the dest input is invalid
        return INVALID_INPUT_PARAMETER;
    }

    if (weight < 0 || weight > VERY_LARGE_NUMBER){
        //if weight input is invalid
        return INVALID_INPUT_PARAMETER;
    }
    
    //if inputs are valid add edge
    pMatrix->matrix[src][dest] = weight;

    return SUCCESS;
}

/**
 * This function should add a collection of new edges into an 
 * AdjacencyMatrix using the input values given. In this case,
 * an array of Edges is provided, each one containing details of
 * a single Edge in the graph (src node, dest node, and weight).
 * 
 * You need to consider validation of the edges as you work your
 * way through them. The function should return SUCCESS if all
 * edges were processed successfully. It should return PARTIAL_SUCCESS
 * if only some of the edges were processed successfully. It should
 * return INVALID_INPUT_PARAMETER if all edges in the array were
 * found to be invalid. Your function should attempt to process all
 * edges before returning the result, ignoring any that are invalid,
 * but ensuring any valid edges are added to the graph successfully.
 * 
 */
int addEdges(AdjacencyMatrix *pMatrix, Edge edges[], int edgeNum)
{ 
    //validation
    if (pMatrix == NULL){
        return INVALID_INPUT_PARAMETER;
    }
    else if (edges == NULL){
        return INVALID_INPUT_PARAMETER;
    }
    else if (edgeNum <= 0){
        return INVALID_INPUT_PARAMETER;
    }

    /**REFERENCE from .h
    typedef struct edge {
        int src;
        int dest;
        int weight;
    } Edge;
    */

    //if all inputs valid then add edges

    //count valid edges
    int numValidEdges = 0;

    for (int i = 0; i < edgeNum; i++){
        int src = edges[i].src;
        int dest = edges[i].dest;
        int weight = edges[i].weight;

        //input validation for each element
        if (src < 0 || src > NUMBER_OF_VERTICES){
            //if the src input is invalid, MOVE ON
            continue;
        }

        else if (dest < 0 || dest > NUMBER_OF_VERTICES){
            //if the dest input is invalid, MOVE ON
            continue;
        }

        else if (weight < 0 || weight > VERY_LARGE_NUMBER){
            //if weight input is invalid, MOVE ON
            continue;
        }

        //if valid then add
        pMatrix->matrix[src][dest] = weight;
        numValidEdges++;
    }

    // returning success code (or other)
    if (numValidEdges == 0){
        //if NO edges were valid
        return INVALID_INPUT_PARAMETER; //right coredef.h code?
    }
    else if (numValidEdges < edgeNum){
        //if NOT ALL edges were valid
        return PARTIAL_SUCCESS; 
    }
    else {
        //if ALL edges were valid
        return SUCCESS;
    }
}

/**
 * This function will receive the name of a file on disk which contains the 
 * data for a graph which has been stored in the form of an adjacency matrix. 
 * The function should read the content from the file and use it to populate 
 * the AdjacencyMatrix provided. The file will be formatted thus:
 * 
 * 0 0 0 0 0 0 0 0 0
 * 0 0 0 0 0 0 0 0 0
 * 0 0 0 0 0 0 0 0 0
 * 0 0 0 0 0 0 0 0 0
 * 0 0 0 0 0 0 0 0 0
 * 0 0 0 0 0 0 0 0 0
 * 0 0 0 0 0 0 0 0 0
 * 0 0 0 0 0 0 0 0 0
 * 0 0 0 0 0 0 0 0 0
 * 0 0 0 0 0 0 0 0 0
 * 
 * I.e., assuming a graph with 10 vertices, this will require a 10 x 10 matrix.
 * 
 * Each line in the file represents the next row in matrix, indexed from 0 to 9.
 * 
 * Each line will record the weight of the relevant edge in the graph. This will
 * be a value of zero (no edge) or a value of greater than zero (signifying that
 * an edge does exist, and the weight of that edge).
 * 
 * The function should return SUCCESS or a relevant error code.
 * 
 */
int loadMatrixFromFile(AdjacencyMatrix *pMatrix, char filename[])
{
    //write matrix into empty AdjacancyMatrix already
    //invalid inputs
    if (pMatrix == NULL || filename == NULL){
        return INVALID_INPUT_PARAMETER;
    }
    //from pptx file IO in c part 2
    FILE *fp;
    fp = fopen(filename, "r");
    if (fp == NULL) {
        return FILE_IO_ERROR;
    }

    for (int i = 0; i < NUMBER_OF_VERTICES; i++) {
        for (int j = 0; j < NUMBER_OF_VERTICES; j++) {
            //from geeksforgeeks
            if(fscanf(fp, "%d", &pMatrix->matrix[i][j]) != 1){
                fclose(fp);
                return FILE_IO_ERROR;    
            } 
        }
        
    }
    
    fclose(fp);
    
    return SUCCESS;
}




int doDepthFirstTraversal(AdjacencyMatrix *pMatrix, int startingNode, int traversalOutput[])
{ 
    //validation
    if (pMatrix == NULL || startingNode < 0 || startingNode >= NUMBER_OF_VERTICES || traversalOutput == NULL){
        return INVALID_INPUT_PARAMETER;
    }

    int currentNode;
    int visitedArray[NUMBER_OF_VERTICES] = {0};
    int stackArray[NUMBER_OF_VERTICES];
    int top = -1;
    int i = 0;

    //first node (not necessarily node 0) is visited
    currentNode = startingNode;
    visitedArray[currentNode] = 1;
    traversalOutput[i++] = currentNode;

    while (1) {
        int notVisited = 0;

        for (int dest = 0; dest < NUMBER_OF_VERTICES; dest++){
            //edge AND node not visited
            if (pMatrix->matrix[currentNode][dest] != 0 && !visitedArray[dest]){
                //currentNode onto stack
                stackArray[++top] = currentNode;

                currentNode = dest;
                visitedArray[currentNode] = 1;

                //for output
                traversalOutput[i++] = currentNode;

                //now visited
                notVisited = 1;
                break;
            }
        }

        if (!notVisited){
            if (top < 0)
                //stack is empty -> traversal complete -> break
                break;
            
            currentNode = stackArray[top--];
        }
    }
    return SUCCESS;
}