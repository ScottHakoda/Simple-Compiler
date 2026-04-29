#pragma once

#ifndef ShowMessages
#define ShowMessages 0
#endif

#if ShowMessages
#include <iostream>
#define MSG(X) do {std::cout << X << std::endl;} while (0)
#else
#define MSG(X) do {} while (0)
#endif