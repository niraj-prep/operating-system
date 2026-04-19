#include <stdio.h>
#include <unistd.h>

int main() {
    pid_t pid = fork();
    
    if (pid < 0) {
        // Fork failed
        printf("Fork failed!\n");
        return 1;
    } 
    else if (pid == 0) {
        // Child process (pid == 0 in child)
        printf("I am the CHILD process\n");
        printf("Child PID: %d\n", getpid());
        printf("Child's parent PID: %d\n", getppid());
    } 
    else {
        // Parent process (pid > 0 in parent)
        printf("I am the PARENT process\n");
        printf("Parent PID: %d\n", getpid());
        printf("Child PID created: %d\n", pid);
    }
    
    return 0;
}
