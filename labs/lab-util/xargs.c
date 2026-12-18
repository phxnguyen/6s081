#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define MAXLINE 512
#define MAXARG  32

// Chay mot command: fork -> con exec, cha wait. (giong graceful shutdown)
//
// argv[1..argc-1] la command + arg co dinh tu dong lenh,
// line la 1 dong doc tu stdin, duoc them lam arg cuoi cung.
//
// Vi du: xargs echo bye  +  dong "hello too"
//        => exec("echo", {"echo", "bye", "hello too", 0})
void
run_command(char *line, int argc, char *argv[])
{
  if(argc + 1 > MAXARG){
    fprintf(2, "xargs: too many arguments\n");
    exit(1);
  }

  char *cmdargv[MAXARG];
  for(int i = 1; i < argc; i++)
    cmdargv[i-1] = argv[i];
  cmdargv[argc-1] = line;
  cmdargv[argc] = 0; // exec yeu cau array ket thuc bang NULL

  int pid = fork();
  if(pid == 0){
    // child: exec thay the toan bo process nay bang lenh moi.
    // neu exec tra ve duoc thi la exec that bai.
    exec(cmdargv[0], cmdargv);
    fprintf(2, "xargs: exec %s failed\n", cmdargv[0]);
    exit(1);
  } else if(pid > 0){
    // parent: doi lenh con chay xong roi moi doc dong tiep theo.
    // doi o day de output khong bi tron va khong tao zombie.
    wait(0);
  } else {
    fprintf(2, "xargs: fork failed\n");
    exit(1);
  }
}

int
main(int argc, char *argv[])
{
  if(argc < 2){
    fprintf(2, "usage: xargs command [args...]\n");
    exit(1);
  }

  char buf[512];
  char line[MAXLINE];
  int linelen = 0;
  int n;

  // read khong dam bao 1 lan = 1 dong, nen duyet tung byte
  // va dung linelen de giu trang thai dong dang doc do dang.
  while((n = read(0, buf, sizeof(buf))) > 0){
    for(int i = 0; i < n; i++){
      if(buf[i] == '\n'){
        line[linelen] = '\0';
        run_command(line, argc, argv);
        linelen = 0;
      } else if(linelen + 1 < MAXLINE){
        line[linelen++] = buf[i];
      }
      // dong dai hon MAXLINE-1: bo qua ky tu thua, van chot o '\n' sau
    }
  }

  if(n < 0){
    fprintf(2, "xargs: read error\n");
    exit(1);
  }

  // dong cuoi cung co the khong co '\n' o cuoi file
  if(linelen > 0){
    line[linelen] = '\0';
    run_command(line, argc, argv);
  }

  exit(0);
}
