// /**
//  * @file    app.c
//  * @brief   Control ECU - simple test application
//  *
//  * Purpose:
//  *  - Test EEPROM HAL (eeprom_storage): save and load a test password and timeout.
//  *  - Test GPTM MCAL (mcal_timer): start one-shot timer and demonstrate callback.
//  *  - Test Buzzer HAL (buzzer): beep patterns to indicate test progress/results.
//  *
//  * Usage:
//  *  - Build & flash this file to the Control ECU board.
//  *  - Watch buzzer beeps for pass/fail and progress. (If you have a status LED,
//  *    you can add GPIO toggles similarly to indicate steps.)
//  *
//  * Notes:
//  *  - This code assumes the following APIs exist (as previously designed):
//  *      void Storage_Init(void);
//  *      Std_ReturnType Storage_SavePassword(const uint8 *pw);
//  *      Std_ReturnType Storage_LoadPassword(uint8 *pw);
//  *      Std_ReturnType Storage_SaveTimeout(uint32 seconds);
//  *      Std_ReturnType Storage_LoadTimeout(uint32 *seconds);
//  *
//  *      void Gptm_Init(void);
//  *      void Gptm_StartTimerMs(Gptm_TimerIdType id, uint32 durationMs,
//  *                             Gptm_TimerModeType mode, Gptm_CallbackType cb);
//  *      void Gptm_StopTimer(Gptm_TimerIdType id);
//  *      void Gptm_DelayMs(uint32 ms);
//  *
//  *      void Buzzer_Init(void);
//  *      void Buzzer_On(void);
//  *      void Buzzer_Off(void);
//  *      void Buzzer_Beep(uint16 durationMs);
//  *
//  *  - Adjust the password length/type to match your COMMON/password.h definition.
//  *  - Include paths must allow including "eeprom_storage.h", "mcal_timer.h", "buzzer.h".
//  */

// #include "std_types.h"
// #include "system_config.h"
// #ifndef Password_t         /* expected to define PASSWORD_LENGTH or Password_t */
// typedef uint8 Password_t[5];
// #endif    
// #include "eeprom.h"     /* HAL EEPROM storage API */
// #include "mcal_timer.h"         /* MCAL timer API */
// #include "buzzer.h"             /* HAL buzzer API */

// /* Fallbacks if your password.h differs.
//  * If you have a typedef like `typedef uint8 Password_t[PASSWORD_LENGTH];`
//  * the below macros will adapt. If password.h already defines Password_t,
//  * these will be skipped.
//  */
// #ifndef PASSWORD_LENGTH
// #define PASSWORD_LENGTH 5U
// #endif

// #ifndef Password_t
// typedef uint8 Password_t[PASSWORD_LENGTH];
// #endif

// /* Test values */
// static const Password_t g_testPassword = { '1','2','3','4','5' }; /* ASCII digits */
// static Password_t g_loadedPassword;
// static uint32 g_testTimeoutSec = 12U;
// static uint32 g_loadedTimeoutSec = 0U;

// /* Flag set by timer callback */
// static volatile boolean g_timerExpiredFlag = FALSE;

// /* Forward declarations */
// static void App_PerformEepromTest(void);
// static void App_PerformTimerAndBuzzerTest(void);
// static void Timer_Callback_LockoutExpiry(void);
// static boolean ComparePasswords(const Password_t a, const Password_t b);

// /* -------------------------------------------------------------------------
//  * Main - test entry point
//  * ---------------------------------------------------------------------- */
// int main(void)
// {
// //     /* Initialize MCAL and HAL components used by the tests */
// //     Gptm_Init();
// //     Buzzer_Init();
// //     Storage_Init();   /* HAL: initialize EEPROM/validate content */

// //     /* Small startup beep to show app started */
// //     Buzzer_Beep(100U);
// //     Gptm_DelayMs(200U);

// //     /* EEPROM test: save and load password + timeout */
// //     App_PerformEepromTest();

// //     /* Timer + Buzzer test: start timer and demonstrate callback and beep patterns */
// //     App_PerformTimerAndBuzzerTest();

// //     /* Final result beep sequence:
// //      *  - 3 short beeps = all tests passed
// //      *  - 1 long beep  = some test failed
// //      *
// //      * Here we check both EEPROM and timer flags. For the timer test we expect
// //      * g_timerExpiredFlag to be set by the callback.
// //      */
// //     if (g_timerExpiredFlag == TRUE &&
// //         ComparePasswords(g_testPassword, g_loadedPassword) == TRUE &&
// //         g_loadedTimeoutSec == g_testTimeoutSec)
// //     {
// //         /* Success: 3 short beeps */
// //         for (uint8 i = 0; i < 3U; ++i)
// //         {
// //             Buzzer_Beep(120U);
// //             Gptm_DelayMs(120U);
// //         }
// //     }
// //     else
// //     {
// //         /* Failure: one long beep */
// //         Buzzer_Beep(1000U);
// //     }

// //     /* End of test: loop forever. You may choose to reset or re-run tests. */
// //     while (1)
// //     {
// //         /* Idle - could add low-power wait or blink LED here */
// //         Gptm_DelayMs(1000U);
// //     }

// //     /* return 0; not reached */
// }

// /* -------------------------------------------------------------------------
//  * EEPROM test implementation
//  * ---------------------------------------------------------------------- */
// static void App_PerformEepromTest(void)
// {
//     Std_ReturnType ret;

//     /* Save test password */
//     ret = Storage_SavePassword((const uint8 *)g_testPassword);
//     if (ret != E_OK)
//     {
//         /* indicate error: long beep */
//         Buzzer_Beep(800U);
//         return;
//     }

//     /* Small pause */
//     Gptm_DelayMs(100U);

//     /* Load password back */
//     ret = Storage_LoadPassword((uint8 *)g_loadedPassword);
//     if (ret != E_OK)
//     {
//         /* indicate error: long beep */
//         Buzzer_Beep(800U);
//         return;
//     }

//     /* Save test timeout */
//     ret = Storage_SaveTimeout(g_testTimeoutSec);
//     if (ret != E_OK)
//     {
//         Buzzer_Beep(800U);
//         return;
//     }

//     Gptm_DelayMs(50U);

//     /* Load timeout back */
//     ret = Storage_LoadTimeout(&g_loadedTimeoutSec);
//     if (ret != E_OK)
//     {
//         Buzzer_Beep(800U);
//         return;
//     }

//     /* Quick success signal: two short beeps */
//     Buzzer_Beep(100U);
//     Gptm_DelayMs(120U);
//     Buzzer_Beep(100U);
//     Gptm_DelayMs(120U);
// }

// /* -------------------------------------------------------------------------
//  * Timer + Buzzer test implementation
//  * ---------------------------------------------------------------------- */
// static void App_PerformTimerAndBuzzerTest(void)
// {
//     /* Reset flag */
//     g_timerExpiredFlag = FALSE;

//     /* Start a one-shot timer for 5 seconds (5000 ms) that will call Timer_Callback_LockoutExpiry */
//     Gptm_StartTimerMs(GPTM_TIMER1, 5000U, GPTM_MODE_ONE_SHOT, Timer_Callback_LockoutExpiry);

//     /* While waiting, demonstrate buzzer short beeps every second */
//     for (uint8 i = 0; i < 5U; ++i)
//     {
//         Buzzer_Beep(80U);     /* quick alive beep */
//         Gptm_DelayMs(900U);   /* wait ~1 second (approx) */
//     }

//     /* Wait a short extra time to ensure callback executed (if system slow) */
//     Gptm_DelayMs(200U);

//     /* If g_timerExpiredFlag not set, signal an error beep pattern */
//     if (g_timerExpiredFlag == FALSE)
//     {
//         /* indicate timer callback didn't run: long beep */
//         Buzzer_Beep(900U);
//     }
//     else
//     {
//         /* Timer callback toggles buzzer briefly; we also beep once here */
//         Buzzer_Beep(200U);
//     }

//     /* Stop timer in case it's still running (safe to call) */
//     Gptm_StopTimer(GPTM_TIMER1);
// }

// /* -------------------------------------------------------------------------
//  * Timer callback
//  * ---------------------------------------------------------------------- */
// static void Timer_Callback_LockoutExpiry(void)
// {
//     /* This runs in ISR context. Keep it short! */
//     g_timerExpiredFlag = TRUE;

//     /* Toggle buzzer quickly to show callback executed (brief non-blocking) */
//     /* Many buzzer HAL functions may call delay — avoid long blocking in ISR.
//      * If Buzzer_On/Off are simple GPIO writes, it is acceptable but keep short.
//      *
//      * If your Buzzer_Beep uses blocking delays (Gptm_DelayMs), DO NOT call it here.
//      * Instead set a flag and handle beep from main loop. Here we do only quick toggle
//      * using Buzzer_On/Buzzer_Off if those are simple pin writes.
//      */
// #ifdef BUZZER_ISR_SAFE_TOGGLE
//     /* If your buzzer driver supports safe non-blocking ISR toggles, use it. */
//     Buzzer_On();
//     /* note: avoid Delay in ISR */
//     /* Buzzer_Off() should be triggered from main loop or another timer */
// #endif
// }

// /* -------------------------------------------------------------------------
//  * Helper utilities
//  * ---------------------------------------------------------------------- */
// static boolean ComparePasswords(const Password_t a, const Password_t b)
// {
//     for (uint8 i = 0; i < PASSWORD_LENGTH; ++i)
//     {
//         if (a[i] != b[i])
//         {
//             return FALSE;
//         }
//     }
//     return TRUE;
// }
