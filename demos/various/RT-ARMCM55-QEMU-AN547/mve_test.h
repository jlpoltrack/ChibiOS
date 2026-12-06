/*
    ChibiOS - Copyright (C) 2006-2026 Giovanni Di Sirio.

    Licensed under the Apache License, Version 2.0 (the "License");
    you may not use this file except in compliance with the License.
    You may obtain a copy of the License at

        http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.
*/

#ifndef MVE_TEST_H
#define MVE_TEST_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
  void mve_test_tick(void);
  bool mve_context_test(void (*puts_fn)(const char *),
                        void (*puthex_fn)(uint32_t),
                        void (*putdec_fn)(uint32_t));
#ifdef __cplusplus
}
#endif

#endif /* MVE_TEST_H */
