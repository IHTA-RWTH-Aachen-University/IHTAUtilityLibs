/**
 * \file thread_model.h
 * \brief Header file defining OS specific thread model macros
 * \author Lukas Vollmer lvo@akustik.rwth-aachen.de
 * \copyright
 * Copyright 2021-2022 Institute for Hearing Technology and Acoustics (IHTA) RWTH Aachen University
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#ifndef IHTA_THREAD_MODEL
#define IHTA_THREAD_MODEL

#if defined( WIN32 )
#	define IHTA_THREADING_WIN32
#elif defined( SUNOS ) || defined( HPUX ) || defined( LINUX ) || defined( __linux__ ) || defined( IRIX ) || defined( DARWIN )
#	define IHTA_THREADING_POSIX
#else
#	error "NO THREAD MODEL DEFINED FOR THIS PLATFORM"
#endif

#endif // IHTA_THREAD_MODEL