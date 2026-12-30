#include "WinTimer.h"

void WinTimer::Update() 
{
	td2 = GetTime();
	dt = (td2 - td) * 0.001f; 
	m_DeltaTime = dt;
	td = td2;
}

WinTimer::WinTimer()
{
	m_DeltaTime = 0.0f;
	dt = 0.0f;
	td2 = 0.0f;
	td = 0.0f;
	frequency = 0;
	performance_timer_start = 0;
	resolution = 0.0;
	mm_timer_start = 0;
	mm_timer_elapsed = 0;
	performance_timer_elapsed = 0;
	performance_timer = false;
	Initialize();
}

void WinTimer::Initialize()													// Initialize Our Timer (Get It Ready)
{
	// Check To See If A Performance Counter Is Available
	// If One Is Available The Timer Frequency Will Be Updated
	if (!QueryPerformanceFrequency((LARGE_INTEGER *) &frequency) || frequency == 0)
	{
		// No Performace Counter Available
		performance_timer	= false;					// Set Performance Timer To false
		mm_timer_start	= timeGetTime();			// Use timeGetTime() To Get Current Time
		resolution = 1.0 / 1000.0;				// Set Our Timer Resolution To .001
		frequency = 1000;						// Set Our Timer Frequency To 1000
		mm_timer_elapsed = mm_timer_start;		// Set The Elapsed Time To The Current Time
	}
	else
	{
		// Performance Counter Is Available, Use It Instead Of The Multimedia Timer
		// Get The Current Time And Store It In performance_timer_start
		QueryPerformanceCounter((LARGE_INTEGER *) &performance_timer_start);
		performance_timer = true;				// Set Performance Timer To true
		// Calculate The Timer Resolution Using The Timer Frequency
		resolution = 1.0 / static_cast<double>(frequency);
		// Set The Elapsed Time To The Current Time
		performance_timer_elapsed	= performance_timer_start;
	}
	td = GetTime();
	td2 = td;
}

float WinTimer::Get_dt() const 
{ 
	return dt; 
}

float WinTimer::GetTime() const						// Get Time In Milliseconds
{
	__int64 time;									// time Will Hold A 64 Bit Integer
	if (performance_timer)							// Are We Using The Performance Timer?
	{
		QueryPerformanceCounter((LARGE_INTEGER *) &time);	// Grab The Current Performance Time
		// Return The Current Time Minus The Start Time Multiplied By The Resolution And 1000 (To Get MS)
		return static_cast<float>((static_cast<double>(time - performance_timer_start) * resolution) * 1000.0);
	}
	else
	{
		// Return The Current Time Minus The Start Time Multiplied By The Resolution And 1000 (To Get MS)
		return static_cast<float>((static_cast<double>(timeGetTime() - mm_timer_start) * resolution) * 1000.0);
	}
}
