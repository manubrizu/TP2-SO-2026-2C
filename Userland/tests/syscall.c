// This is a personal academic project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++ and C#: http://www.viva64.com
#include "syscall.h"
#include <stdint.h>
#include <syscalls.h>
#include <programs.h>

int64_t my_getpid() {
  return sys_getpid();
}

int64_t my_create_process(char *name, uint64_t argc, char *argv[]) {
  const Program *program = findProgram(name);
  if(program == NULL){
    return -1;
  }
  return sys_create_process(program->entry, argc, argv, name, NULL);
}

int64_t my_nice(uint64_t pid, uint64_t newPrio) {
  return sys_nice((int64_t) pid, newPrio);
}

int64_t my_kill(uint64_t pid) {
  return sys_kill((int64_t) pid);
}

int64_t my_block(uint64_t pid) {
  return sys_block((int64_t) pid);
}

int64_t my_unblock(uint64_t pid) {
  return sys_unblock((int64_t) pid);
}

int64_t my_sem_open(char *sem_id, uint64_t initialValue) {
  return sys_sem_open(sem_id, initialValue) == 0;   // 1 si salió bien, 0 si falló
}

int64_t my_sem_wait(char *sem_id) {
  return sys_sem_wait(sem_id);
}

int64_t my_sem_post(char *sem_id) {
  return sys_sem_post(sem_id);
}

int64_t my_sem_close(char *sem_id) {
  return sys_sem_close(sem_id);
}

int64_t my_yield() {
  sys_yield();
  return 0;
}

int64_t my_wait(int64_t pid) {
  return sys_waitpid(pid);
}

uint64_t my_mem_free(){
  MemStatus st;
  sys_mem_status(&st);
  return st.free;
}
