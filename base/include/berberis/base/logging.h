/*
 * Copyright (C) 2014 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef BERBERIS_BASE_LOGGING_H_
#define BERBERIS_BASE_LOGGING_H_

#if defined(ANDROID)

#include <cutils/log.h>  // IWYU pragma: export.

#include "berberis/base/scoped_errno.h"

// Set to 1 to compile in Warning or Debug diagnostics.
#ifndef BERBERIS_ENABLE_LOGW
#define BERBERIS_ENABLE_LOGW 0
#endif

#ifndef BERBERIS_ENABLE_LOGD
#define BERBERIS_ENABLE_LOGD 0
#endif

// We must save errno and restore it when we are doing logging (b/27992399).
// Disabled levels do not evaluate log arguments or access errno.
#undef LOG_PRI
#define LOG_PRI(priority, tag, ...)                                                \
  ((((priority) != ANDROID_LOG_WARN || BERBERIS_ENABLE_LOGW) &&                    \
    ((priority) != ANDROID_LOG_DEBUG || BERBERIS_ENABLE_LOGD))                     \
       ? (::berberis::ScopedErrno(), android_printLog(priority, tag, __VA_ARGS__)) \
       : 0)

#undef LOG_TAG
#define LOG_TAG "berberis"

#else  // defined(ANDROID)

#error "Only ANDROID builds are supported"

#endif

#endif  // BERBERIS_BASE_LOGGING_H_
