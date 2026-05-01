#include "process.h"
#include "dirent.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define ulong unsigned long
#define MAX_PROCESSES 4096 * 100

void parse_process(int pid);

struct proc_info {
  int pid;
  char name[64];
  char state;
  ulong utime;
  ulong stime;
  double cpu_usage;
  ulong memory;
};

static struct proc_info proc_list[MAX_PROCESSES] = {0};
static ulong prev_proc_time[MAX_PROCESSES] = {0};
static int proc_count = 0;

extern ulong global_total_cpu;
extern ulong global_prev_total_cpu;

int compare(const void *a, const void *b) {
  double diff =
      ((struct proc_info *)b)->cpu_usage - ((struct proc_info *)a)->cpu_usage;

  if (diff > 0)
    return 1;
  if (diff < 0)
    return -1;
  return 0;
}

void scan_proc_folder() {
  DIR *dir = opendir("/proc");
  if (!dir) {
    return;
  }
  struct dirent *entry;

  proc_count = 0;

  while ((entry = readdir(dir)) != NULL) {
    if (entry->d_type != DT_DIR) {
      continue;
    }
    int pid = atoi(entry->d_name);
    if (pid <= 0) {
      continue;
    }
    parse_process(pid);
  }

  closedir(dir);

  qsort(proc_list, proc_count, sizeof(struct proc_info), compare);

  for (int i = 0; i < 20 && i < proc_count; i++) {
    printf("pid: %d, name: %s, cpu: %.2f, memory: %lu\n", proc_list[i].pid,
           proc_list[i].name, proc_list[i].cpu_usage, proc_list[i].memory);
  }
}

void parse_process(int pid) {

  if (pid >= MAX_PROCESSES) {
    return;
  }

  struct proc_info *proc = &proc_list[proc_count++];
  proc->pid = pid;

  char path[256];
  snprintf(path, sizeof(path), "/proc/%d/comm", pid);

  FILE *fp = fopen(path, "r");
  if (fp == NULL) {
    return;
  }
  // fscanf(fp, "%s", proc->name);
  if (fgets(proc->name, sizeof(proc->name), fp)) {
    proc->name[strcspn(proc->name, "\n")] = 0;
  }
  fclose(fp);

  snprintf(path, sizeof(path), "/proc/%d/stat", pid);

  fp = fopen(path, "r");
  if (fp == NULL) {
    return;
  }
  char buf[1024];
  fgets(buf, sizeof(buf), fp);
  fclose(fp);

  char *rparen = strrchr(buf, ')');
  if (!rparen) {
    return;
  }
  char *ptr = rparen + 2; // skip  ") "
  if (sscanf(ptr, "%c ", &proc->state) != 1) {
    return;
  }

  char *token = strtok(ptr, " ");
  int field = 1;
  while (token) {
    if (field == 13) {
      proc->utime = strtoul(token, NULL, 10);
    }
    if (field == 14) {
      proc->stime = strtoul(token, NULL, 10);
    }
    field++;
    token = strtok(NULL, " ");
  }

  ulong proc_time = proc->utime + proc->stime;

  ulong delta_proc_time = proc_time - prev_proc_time[pid];
  ulong delta_total = global_total_cpu - global_prev_total_cpu;
  if (delta_total == 0) {
    proc->cpu_usage = 0;
  } else {
    proc->cpu_usage = (double)delta_proc_time / delta_total;
  }
  int num_cpus = sysconf(_SC_NPROCESSORS_ONLN);
  proc->cpu_usage = proc->cpu_usage * 100.0 * num_cpus;

  prev_proc_time[pid] = proc_time;

  snprintf(path, sizeof(path), "/proc/%d/status", pid);
  fp = fopen(path, "r");
  if (fp == NULL) {
    return;
  }
  while (fp && fgets(buf, sizeof(buf), fp) != NULL) {
    if (sscanf(buf, "VmRSS: %lu", &proc->memory) == 1) {
      break;
    }
  }
  fclose(fp);

  // printf("pid: %d, name: %s, cpu: %.2f, memory: %lu\n", proc->pid,
  // proc->name,
  //        proc->cpu_usage, proc->memory);
}
