#include <stdio.h>
#include <stdlib.h>

int main() {
    /*map size
    
    -Giving "height = 20" means robot will have 18 free height spaces
    -Same with width
    -Best to use odd numbers (1,3,5...) so the robot can appear at the center

    */
    int mapAHeight = 10;
    int mapAWidth = 15;
    int mapBHeight = 5;
    int mapBWidth = 19;
    
    //Space between maps
    int spaceMaps = 4;

    /*
    
        robotALoc[2] = {x, y} shows where the robotA will appear
        robotBLoc[2] = {x, y} shows where the robotB will appear
        -x and y start to count from 0 rather than 1 like with mapAHeight and mapAWidth

    */

    int robotALoc[2] = {7, 3};
    int robotBLoc[2] = {7, 3};

    /*
        
        Calculating, so if first map is smaller in height than second map, it will be centered.
    
    */

    char *biggerMap = malloc(1);
    int *heightDiff = malloc(1 * sizeof(int));
    *heightDiff = abs(mapAHeight - mapBHeight);
    if (mapAHeight > mapBHeight) {
        *biggerMap = 'A'; 
    } else if (mapBHeight > mapAHeight) {
        *biggerMap = 'B';
    } else {
        free(biggerMap);
    }

    if (*heightDiff == 0) {
        free(heightDiff);
        for (int i = 0; i < mapAHeight; i++) {
            if (i == 0 || i == mapAHeight - 1) {
                //Robots A walls of the map
                for (int j = 0; j < mapAWidth; j++) {
                    printf("#");
                }
                for (int i = 0; i < spaceMaps; i++) {
                    printf(" ");
                }
                //Robots B walls of the map
                for (int j = 0; j < mapBWidth; j++) {
                    printf("#");
                }
                printf("\n");
            } else {
                //Robots A map
                printf("#");
                for (int j = 1; j < mapAWidth - 1; j++) {
                    if (robotALoc[1] == i && robotALoc[0] == j) {
                        printf("A");
                    } else {
                        printf(" ");
                    }
                }
                printf("#");
                for (int i = 0; i < spaceMaps; i++) {
                    printf(" ");
                }
                //Robots B map
                printf("#");
                for (int j = 1; j < mapBWidth - 1; j++) {
                    if (robotBLoc[1] == i && robotBLoc[0] == j) {
                        printf("B");
                    } else {
                        printf(" ");
                    }
                }
                printf("#");

                printf("\n");
            }
        }
    } else {
        int spaceUp = *heightDiff / 2;
        int flag = 0;
        if (*biggerMap == 'A') {
            for (int i = 0; i < mapAHeight; i++) {
                for (int j = 0; j < mapAWidth; j++) {
                    if (i == 0 || i == mapAHeight - 1) {
                        printf("#");
                    } else if (j == 0 || j == mapAWidth - 1) {
                        printf("#");
                    } else if (robotALoc[1] == i && robotALoc[0] == j) {
                        printf("A");
                    } else {
                        printf(" ");
                    } 
                }
                if (i != spaceUp && flag == 0) {
                    printf("\n");
                } else {
                    flag = 1;   
                }
                if (flag) {
                    for (int j = 0; j < spaceMaps; j++) {
                        printf(" ");
                    }
                    if (i == spaceUp || i == mapBHeight + spaceUp - 1) {
                        for (int j = 0; j < mapBWidth; j++) {
                            printf("#");
                        }
                    }
                    if (i == mapBHeight + spaceUp - 1) {
                        flag = 0;
                    } else if (i > spaceUp) {
                        printf("#");
                        for (int j = 1; j < mapBWidth - 1; j++) {
                            if (robotBLoc[1] == i - spaceUp && robotBLoc[0] == j) {
                                printf("B");
                            } else {
                                printf(" ");
                            }
                        }
                        printf("#");
                    }
                    printf("\n");
                }
            }
        } else {
            for (int i = 0; i < mapBHeight; i++) {
                if (i == spaceUp) {
                    flag = 1;
                    for (int j = 0; j < mapAWidth; j++) {
                        printf("#");
                    }
                } else if (i == mapAHeight + spaceUp - 1) {
                    flag = 0;
                    for (int j = 0; j < mapAWidth; j++) {
                        printf("#");
                    }
                } else if (flag) {
                    for (int j = 0; j < mapAWidth; j++) {
                        if (j == 0 || j == mapAWidth - 1) {
                            printf("#");
                        } else if (robotALoc[1] == i - spaceUp && robotALoc[0] == j) {
                            printf("A");
                        } else {
                            printf(" ");
                        } 
                    }
                } else {
                    for (int j = 0; j < mapAWidth; j++) {
                        printf(" ");
                    }
                }
                for (int j = 0; j < spaceMaps; j++) {
                    printf(" ");
                }
                if (i == 0 || i == mapBHeight - 1) {
                    for (int j = 0; j < mapBWidth; j++) {
                        printf("#");
                    }
                } else {
                    printf("#");
                    for (int j = 1; j < mapBWidth - 1; j++) {
                        if (robotBLoc[1] == i - spaceUp && robotBLoc[0] == j) {
                            printf("B");
                        } else {
                            printf(" ");
                        }
                    }
                    printf("#");
                }
                printf("\n");
            }
        }
        free(biggerMap);
        free(heightDiff);
    }
}