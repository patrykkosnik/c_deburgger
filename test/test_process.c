#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <errno.h>
#include <lib_c_deburgger/process.h>
#include <signal.h>
#include <unistd.h>

void redirect_std(void) {

  cr_redirect_stdout();
  cr_redirect_stderr();
}

Test(process, test_launch) {
  Process *proc = process_launch("yes");

  int ret = kill(process_pid(proc), 0);
  cr_expect_neq(-1, ret);
  cr_expect_neq(ESRCH, errno);
  process_destroy(proc);
}

Test(process, test_create) {
  pid_t pid = 10;
  Process *proc = process_create(pid, true);

  cr_expect_not_null(proc);
  process_destroy(proc);
}
Test(process, test_attach_0, .init = redirect_std, .exit_code = 255) {
  process_attach(0);
}
Test(process, test_attach) {}
Test(process, test_destroy) {}
Test(process, test_resume) {}
Test(process, test_pid) {}
Test(process, test_sreason_create) {}
Test(process, test_sreason_wait_on_signal) {}
