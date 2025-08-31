#include <iostream>
#include <unistd.h>      // for pipe, fork, read, write, close
#include <sys/types.h>   // for pid_t
#include <chrono>        // for timing

using namespace std;

int main() {
    int fd[2];
    if (pipe(fd) == -1) {
        cerr << "Pipe Failed" << endl;
        return 1;
    }

    pid_t pid = fork();
    if (pid == -1) {
        cerr << "Fork Failed" << endl;
        return 1;
    }

    const int N = 1000000;  // number of messages

    if (pid == 0) {
        // Child process
        close(fd[0]); // Close unused read end
        int msg = 42; // dummy message

        for (int i = 0; i < N; i++) {
            write(fd[1], &msg, sizeof(msg));
        }

        close(fd[1]); // Close write end
        return 0;
    } else {
        // Parent process
        close(fd[1]); // Close unused write end
        int msg;

        auto start = chrono::high_resolution_clock::now();

        for (int i = 0; i < N; i++) {
            read(fd[0], &msg, sizeof(msg));
        }

        auto end = chrono::high_resolution_clock::now();
        close(fd[0]);

        chrono::duration<double, micro> elapsed = end - start;

        cout << "Transferred " << N << " messages in "
             << elapsed.count() << " microseconds." << endl;
        cout << "Average latency per message: "
             << (elapsed.count() / N) << " microseconds." << endl;
    }

    return 0;
}
