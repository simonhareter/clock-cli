#include "notification.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

void send_notification(const char *message)
{
  pid_t pid = fork();

  if (pid < 0)
  {
    perror("fork failed");
    exit(EXIT_FAILURE);
  }

  // 0 is the id of the child process created to call notify-send
  if (pid == 0)
  {
    execlp("notify-send", "notify-send", "Clock CLI", message, (char *)NULL);

    perror("execlp failed");
    _exit(NOTIFICATION_FAILED_STATUS_CODE);
  }

  int status;

  if (waitpid(pid, &status, 0) == -1)
  {
    perror("waitpid failed\r");
    return;
  }

  if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
  {
    printf("\rfailed to execute the notification command\n\r");
    printf("The alarm is ringing ring ring....\r\n");
  }
}
