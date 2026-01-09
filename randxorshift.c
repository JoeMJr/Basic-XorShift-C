#include <stdio.h>
#include <time.h>   // For time() // and for clock
#include <stdlib.h> // For rand() and srand()
#include <limits.h>

//Started off as me goofing off in my data mining class
//I am gonig back to add some benchmarking against the built in method

struct xorshift32_state {
  unsigned int a;
};
//
struct xorshift32_state start;
//struct xorshift32_state start = {z};
//time_t currentTime = time(NULL);
//printf("Seconds since January 1, 1970 = %ld\n", currentTime);
//start.a = (unsigned int) currentTime;
//struct xorshift32_state *rando = &start;
//rando = &start;
//
unsigned int xorshiftTransform(struct xorshift32_state *state) {
    unsigned int x = state->a;

    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    
    return state->a = x;
}

int randumb(){
    unsigned int test = start.a;

    if(test == 0){
        time_t currentTime = time(NULL);
        //printf("Seconds since January 1, 1970 = %ld\n", currentTime);
        start.a = (unsigned int) currentTime;
        //printf("I was not set!\n");
    }
    struct xorshift32_state *rando = &start;
    rando = &start;
    unsigned int z = xorshiftTransform(rando);
    start.a = z;
    //count += 1;
    int casted = (int) z;
    // old solution to negatives
    //if(casted < 0)
    //    casted = INT_MAX + casted;
    //return casted;
    int mask = casted >> (sizeof(int) * 8 - 1);
    return ((mask + casted) ^ mask);
}

int randumbrange(int min, int max){
    unsigned int test = start.a;
    
    if(test == 0){
        time_t currentTime = time(NULL);
        //printf("Seconds since January 1, 1970 = %ld\n", currentTime);
        start.a = (unsigned int) currentTime;
        //printf("I was not set!\n");
    }
    struct xorshift32_state *rando = &start;
    rando = &start;
    unsigned int z = xorshiftTransform(rando);
    start.a = z;
    //count += 1;
    int casted = (int) z;
    // old solution to negatives
    //if(casted < 0)
    //    casted = INT_MAX + casted;
    //return casted;
    int mask = casted >> (sizeof(int) * 8 - 1);
    int result = ((mask + casted) ^ mask);
    return (result % max ) + min;
}

int main()
{
    printf("Hello World\n");
    float startTime;
    float endTime;
    float timeElapsed;
    //time_t seconds;
    
    //seconds = time(NULL);
    //printf("Seconds since January 1, 1970 = %ld\n", seconds);
    //int test = randumb();
    //printf("Random? %d\n", test);
    printf("Random Tests:\n");
    printf("Generating 100 random numbers using XORShift:\n");
    startTime = (float)clock()/CLOCKS_PER_SEC;
    for(int i = 0; i < 100; i++){
        printf("Random? %d\n", randumb());
    }
    endTime = (float)clock()/CLOCKS_PER_SEC;
    timeElapsed = endTime - startTime;
    printf("1: Time passsed in seconds: %f\n", timeElapsed);

    printf("Generating 100 random numbers between 1 and 8 using XORShift:\n");
    startTime = (float)clock()/CLOCKS_PER_SEC;
    for(int i = 0; i < 100; i++){
        printf("Random? %d\n", randumbrange(1, 8));
    }
    endTime = (float)clock()/CLOCKS_PER_SEC;
    timeElapsed = endTime - startTime;
    printf("2: Time passsed in seconds: %f\n", timeElapsed);


    //========================================================================
    srand(time(NULL));
    startTime = (float)clock()/CLOCKS_PER_SEC;
    printf("Generating 100 random numbers using built in:\n");
    for (int i = 0; i < 100; i++) {
        int randomNumber = rand(); // Generates a number between 0 and RAND_MAX
        printf("Built in Random? %d\n", randomNumber); //(rand() % (max - min + 1)) + min; for a specific range
    }
    endTime = (float)clock()/CLOCKS_PER_SEC;
    timeElapsed = endTime - startTime;
    printf("3: Time passsed in seconds: %f\n", timeElapsed);

    printf("Generating 100 random numbers between 1 and 8:\n");
    startTime = (float)clock()/CLOCKS_PER_SEC;
    for (int i = 0; i < 100; i++) {
        int randomNumber = (rand() % 8) + 1;; // Generates a number between 0 and RAND_MAX
        printf("Built in Random? %d\n", randomNumber); //(rand() % (max - min + 1)) + min; for a specific range
    }
    endTime = (float)clock()/CLOCKS_PER_SEC;
    timeElapsed = endTime - startTime;
    printf("4: Time passsed in seconds: %f\n", timeElapsed);
    
    return 0;
}