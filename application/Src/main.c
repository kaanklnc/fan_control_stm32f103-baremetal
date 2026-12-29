#include "system.h"

int main(void)
{
	System_Init();

	for (;;)
	{
		System_Task();
	}
}
