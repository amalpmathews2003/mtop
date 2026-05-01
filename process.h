#pragma once

typedef unsigned long ulong;

struct proc_info {
  int pid;
  char name[64];
  char state;
  ulong utime;
  ulong stime;
  double cpu_usage;
  ulong memory;
};

void scan_proc_folder();

int get_proc_count();
struct proc_info *get_proc_list();
