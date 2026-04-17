#include "adj_matrix.h"
#include "dijkstra.h"
#include <stdio.h>
#include <stdlib.h>

int main(){
    //create adj matrix 
    AdjacencyMatrix *pNewMatrix; 
    pNewMatrix = createAdjacencyMatrix(0);

    //manually enter flight times
    //OUTBOUND
    //dun->edi
    addEdge(pNewMatrix, 0, 1, 30);
    //dun->lon
    addEdge(pNewMatrix, 0, 2, 85);
    //edi->par
    addEdge(pNewMatrix, 1, 3, 115);
    //edi->lon
    addEdge(pNewMatrix, 1, 2, 75);
    //lon->mad
    addEdge(pNewMatrix, 2, 4, 115);
    //par->mad
    addEdge(pNewMatrix, 3, 4, 115);

    //RETURN
    addEdge(pNewMatrix, 4, 2, 105);
    addEdge(pNewMatrix, 3, 2, 120);
    addEdge(pNewMatrix, 3, 1, 110);
    addEdge(pNewMatrix, 2, 1, 75);
    addEdge(pNewMatrix, 1, 0, 45);
    //displayMatrix(); from tester.c but 5 instead of 10 vertices
    printf("\nDisplaying content of Adjacency Matrix of previous flight times:\n");
    for (int i=0; i<5; i++)
    {
        for (int j=0; j<5; j++)
        {
            printf("[%d] ", pNewMatrix->matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    //compare [i][j] to [j][i] 
    for (int i = 0; i < 5; i++){
        for (int j = 0; j < 5; j++){
            //find non-zero pairs
            if (pNewMatrix->matrix[i][j] != 0 && pNewMatrix->matrix[j][i] != 0){
                if (pNewMatrix->matrix[j][i] == pNewMatrix->matrix[i][j]){
                    break;
                }
                else if (pNewMatrix->matrix[j][i] < pNewMatrix->matrix[i][j]){
                    //delete [i][j]
                    pNewMatrix->matrix[i][j] = 0;
                    printf("Flight from airport %d to airport %d is eliminated\n", i, j);
                }
                else if (pNewMatrix->matrix[j][i] > pNewMatrix->matrix[i][j]){
                    //delete [j][i]
                    pNewMatrix->matrix[j][i] = 0;
                    printf("Flight from airport %d to airport %d is eliminated\n", j, i);
                }
            }
        }  
    }
    printf("\nKEY\nAirport\tNumber\nDundee\t0\nEdin\t1\nLondon\t2\nParis\t3\nMadrid\t4\n");
    //displayMatrix(); from tester.c but 4 instead of 10 vertices
    printf("\nDisplaying content of Adjacency Matrix of flight times:\n");
    for (int i=0; i<5; i++)
    {
        for (int j=0; j<5; j++)
        {
            printf("[%d] ", pNewMatrix->matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
    return 0;
}



