#include "cpu.h"
#include "memory.h"
#include "process.h"
#include <termbox2.h>

void draw_ui();

int main() {
  tb_init();

  struct tb_event ev;

  read_cpu_stats();
  scan_proc_folder();

  while (1) {

    if (tb_peek_event(&ev, 0)) {
      if (ev.type == TB_EVENT_KEY && ev.ch == 'q') {
        break;
      }
    }

    read_cpu_stats();
    get_memory_usage();
    scan_proc_folder();
    tb_clear();

    draw_ui();
    tb_present();
    usleep(500 * 1000);
  }

  tb_shutdown();
  return 0;
}

void draw_ui() {
  tb_printf(0, 0, TB_WHITE, TB_DEFAULT, "MTOP");

  tb_printf(0, 2, TB_YELLOW, TB_DEFAULT,
            "PID     NAME             CPU%%     MEM(KB)");

  struct proc_info *proc_list = get_proc_list();
  int proc_count = get_proc_count();

  for (int i = 0; i < 20 && i < proc_count; i++) {
    struct proc_info *proc = &proc_list[i];
    tb_printf(0, 3 + i, TB_WHITE, TB_DEFAULT, "%-6d   %-15s   %-6.2f   %-6lu",
              proc->pid, proc->name, proc->cpu_usage, proc->memory);
  }
}
