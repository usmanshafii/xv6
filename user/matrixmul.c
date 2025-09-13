#include "kernel/types.h"
#include "user/user.h"
#include "kernel/stat.h"


int A[10][10] = {
  {2,2,2,2,2,2,2,2,2,2},
  {2,2,2,2,2,2,2,2,2,2},
  {2,2,2,2,2,2,2,2,2,2},
  {2,2,2,2,2,2,2,2,2,2},
  {2,2,2,2,2,2,2,2,2,2},
  {2,2,2,2,2,2,2,2,2,2},
  {2,2,2,2,2,2,2,2,2,2},
  {2,2,2,2,2,2,2,2,2,2},
  {2,2,2,2,2,2,2,2,2,2},
  {2,2,2,2,2,2,2,2,2,2}
};

int B[10][10] = {
  {2,2,2,2,2,2,2,2,2,2},
  {2,2,2,2,2,2,2,2,2,2},
  {2,2,2,2,2,2,2,2,2,2},
  {2,2,2,2,2,2,2,2,2,2},
  {2,2,2,2,2,2,2,2,2,2},
  {2,2,2,2,2,2,2,2,2,2},
  {2,2,2,2,2,2,2,2,2,2},
  {2,2,2,2,2,2,2,2,2,2},
  {2,2,2,2,2,2,2,2,2,2},
  {2,2,2,2,2,2,2,2,2,2}
};

int
main(void)
{
    int p[2];
    pipe(p);   // p[0] = read end, p[1] = write end

    for(int i=0; i<10; i++){
        if(fork() == 0){
            // child computes row i
            int row[10];
            for(int j=0; j<10; j++){
                int sum = 0;
                for(int k=0; k<10; k++){
                    sum += A[i][k] * B[k][j];
                }
                row[j] = sum;
            }
            // send row to parent
            write(p[1], row, sizeof(row));
            exit(0);
        }
    }

    // parent collects all rows
    for(int i=0; i<10; i++){
        int row[10];
        read(p[0], row, sizeof(row));
//      printf("Row %d: ", i);
        for(int j=0; j<10; j++){
            printf("%d ", row[j]);
        }
        printf("\n");
        wait((int*)0);  // clean up one child
    }

    exit(0);
}
