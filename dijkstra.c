/**
 * FILE: DIJKSTRA.C
 * 
 * THIS FILE  CONTAINS EMPTY / DO-NOTHING IMPLEMENTATIONS
 * FOR THE FUNCTIONS REQUIRED OF DIJKSTRA'S ALGORITHM 
 *
 * DO NOT RENAME THESE FUNCTIONS OR CHANGE THEIR RETURN
 * TYPES OR INPUT PARAMETERS.
 *
 * YOU NEED TO COMPLETE THE IMPLEMENTATION OF THESE
 * FUNCTIONS. 
 *
 * THESE FUNCTIONS RECEIVE INPUT PARAMETERS THAT WILL
 * PROVIDE THEM WITH THE INFORMATION THAT THEY REQUIRE. 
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
#include <stddef.h>
#include "adj_matrix.h" // provides the definition of the 'Adjacency Matrix' struct which is required for one of the functions below
#include "dijkstra.h"   // provides the definition of structs and functions for the Dijkstra implementation

/** reference structs
 * typedef struct dijkstra_table_entry {
    bool visited;
    int distance;
    int predecessor;
} DijkstraTableEntry; 

typedef struct dijkstra_table {
    DijkstraTableEntry table[NUMBER_OF_VERTICES];
} DijkstraTable;
 */
int runDijsktraAlgorithm(AdjacencyMatrix *pMatrix, DijkstraTable *pTable, int startNode)
{
    // validation
    if (pMatrix == NULL || pTable == NULL){
        return INVALID_INPUT_PARAMETER;
    }
    else if (startNode < 0 || startNode >= NUMBER_OF_VERTICES){
        return INVALID_INPUT_PARAMETER;
    }

    //start node -> start node distance always 0
    pTable->table[startNode].distance = 0;

    for (int count = 0; count < (NUMBER_OF_VERTICES -1); count++){
        //find node 
        int minDist = VERY_LARGE_NUMBER;
        int u = -1;

        for (int v = 0; v < NUMBER_OF_VERTICES; v++){
            //not visited and distance is smaller or equal then make new minDist
            if (!pTable->table[v].visited && pTable->table[v].distance <= minDist){
                minDist = pTable->table[v].distance;
                u = v;
            }
        }

        //if all nodes left are unreachable
        if (u == -1)
            break;

        //visited    
        pTable->table[u].visited = true;
        
        for (int v = 0; v < NUMBER_OF_VERTICES; v++){
            int edgeWeight = pMatrix->matrix[u][v];

            if (edgeWeight > 0 && !pTable->table[v].visited){
                int newDist = pTable->table[u].distance + edgeWeight;

                //only if its shorter update
                if (newDist < pTable->table[v].distance){
                    pTable->table[v].distance = newDist;
                    pTable->table[v].predecessor = u;
                }
            }
        }       
    }
    //from video:
    //for each edge (v,w)
        //if dist[v] + len(v,w) < dist[w]:
            //dist[w] = dist[v] + len(v,w)
            //prev[w] = v
    return SUCCESS;
}


/**
 * This function should determine the shortest path that exists on a graph 
 * from a given starting node (nodeFrom) to a given end node (nodeTo). 
 * The function expects to receive a pre-populated DijkstraTable which already 
 * contains the outcome of running the Dijkstra algorithm on a graph. It will 
 * also be provided with an array (pathFound) into which the shortest path should 
 * be recorded. The path should be recorded in reverse order; showing, from the 
 * end node, the predecessors that lead us there from the start node. 
 * For example, if the shortest path on graph from node 2 to node 8 was found 
 * to be 2 -> 4 -> 5 -> 8. The content that would be recorded in the ‘pathFound’ 
 * variable would be as follows: [8][5][4][2]. I.e., it shows the relevant nodes 
 * in the path, in reverse order. This includes the start and end node too. After the 
 * function is called, the 'pathFound' will be inspected to determine whether the 
 * algorithm has been completed successfully. 
 * 
 * The function should return SUCCESS or a relevant error code.
 */
int getShortestPathFrom(DijkstraTable *pTable, int nodeFrom, int nodeTo, int pathFound[])
{
    //input validation
    if (pTable == NULL || pathFound == NULL){
        return INVALID_INPUT_PARAMETER;
    }
    else if (nodeFrom < 0 || nodeFrom >= NUMBER_OF_VERTICES || nodeTo < 0 || nodeTo >= NUMBER_OF_VERTICES){
        return INVALID_INPUT_PARAMETER;
    }

    if (pTable->table[nodeTo].distance == VERY_LARGE_NUMBER){
        return INVALID_INPUT_PARAMETER;
    }
    //start from end dest
    int currentNode = nodeTo;
    int index = 0;

    while (currentNode != -1){
        pathFound[index++] = currentNode;
        currentNode = pTable->table[currentNode].predecessor;
    }

    //check start node
    if (pathFound[index - 1] != nodeFrom){
        return INVALID_INPUT_PARAMETER;
    }
    
    return SUCCESS;
}