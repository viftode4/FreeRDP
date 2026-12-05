
#include <winpr/crt.h>
#include <winpr/thread.h>
#include <winpr/handle.h>

/* Close the handle of a thread that is just returning. Either the thread frees itself
 * (detached) or CloseHandle joins and frees it; with the old unsynchronized check some
 * threads were freed by neither (seen as leaks under ASan/LSan). */

static DWORD WINAPI close_running_thread(WINPR_ATTR_UNUSED LPVOID arg)
{
	return 0;
}

int TestThreadCloseRunning(int argc, char* argv[])
{
	WINPR_UNUSED(argc);
	WINPR_UNUSED(argv);

	for (size_t x = 0; x < 5000; x++)
	{
		HANDLE thread = CreateThread(nullptr, 0, close_running_thread, nullptr, 0, nullptr);
		if (!thread)
			return -1;
		if (!CloseHandle(thread))
			return -1;
	}

	/* give detached threads time to finish and free themselves */
	Sleep(500);
	return 0;
}
