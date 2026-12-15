#pragma once
#if defined(ORE_CORE_BUILD)
#define ORE_API __declspec(dllexport)
#elif defined(ORE_LIVE)
#define ORE_API __declspec(dllimport)
#else
#define ORE_API
#endif
