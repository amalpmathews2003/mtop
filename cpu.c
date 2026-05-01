#include "cpu.h"
#include <fcntl.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

typedef unsigned long ulong;

#define MAX_CPUS 128

static struct cpu_stats {
  short cpu_id;
  ulong user;
  ulong nice;
  ulong system;
  ulong idle;
  ulong iowait;
  ulong irq;
  ulong softirq;
} cpu_stats = {0};

static ulong prev_total[MAX_CPUS] = {0};

static ulong prev_idle[MAX_CPUS] = {0};

ulong global_total_cpu;
ulong global_prev_total_cpu;

bool parse_cpu_stats(char *buf) {
  // cpu  4705 150 2260 105000 120 0 80 0
  // user nice system idle iowait irq softirq
  //
  if (strncmp(buf, "cpu", 3) != 0) {
    return false;
  }

  char cpu_label[10];
  int count =
      sscanf(buf, "%s %lu %lu %lu %lu %lu %lu %lu", cpu_label, &cpu_stats.user,
             &cpu_stats.nice, &cpu_stats.system, &cpu_stats.idle,
             &cpu_stats.iowait, &cpu_stats.irq, &cpu_stats.softirq);
  if (count != 8) {
    return false;
  }

  if (strcmp(cpu_label, "cpu") == 0) {
    cpu_stats.cpu_id = -1;
  } else {
    sscanf(cpu_label, "cpu%hd", &cpu_stats.cpu_id);
  }

  int idx = cpu_stats.cpu_id == -1 ? 0 : cpu_stats.cpu_id + 1;

  ulong total = cpu_stats.user + cpu_stats.nice + cpu_stats.system +
                cpu_stats.idle + cpu_stats.iowait + cpu_stats.irq +
                cpu_stats.softirq;
  ulong idle = cpu_stats.idle + cpu_stats.iowait;

  ulong delta_total = total - prev_total[idx];
  ulong delta_idle = idle - prev_idle[idx];

  double cpu_usage =
      delta_total == 0 ? 0 : 1.0 - (double)delta_idle / delta_total;
  if (cpu_usage < 0 || cpu_usage > 1.0) {
    cpu_usage = 0;
  }

  prev_total[idx] = total;
  prev_idle[idx] = idle;

  // if (cpu_stats.cpu_id == -1)
  //   printf("CPU (total): %.2f%%\n", cpu_usage * 100.0);
  // else
  //   printf("CPU%d: %.2f%%\n", cpu_stats.cpu_id, cpu_usage * 100.0);

  if (cpu_stats.cpu_id == -1) {
    global_prev_total_cpu = global_total_cpu;
    global_total_cpu = total;
  }

  return true;
}

void read_cpu_stats() {
  FILE *fp = fopen("/proc/stat", "r");

  if (fp == NULL) {
    perror("fopen");
    return;
  }

  char buf[1024];

  while (fgets(buf, sizeof(buf), fp)) {
    parse_cpu_stats(buf);
  }

  fclose(fp);
}
