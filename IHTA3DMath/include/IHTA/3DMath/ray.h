/**
 * \file ray.h
 * \brief Header for the 3D ray class.
 * \author Pascal Palenda ppa@akustik.rwth-aachen.de
 * \copyright
 * Copyright 2021-2023 Institute for Hearing Technology and Acoustics (IHTA) RWTH Aachen University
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

#ifndef INCLUDE_WATCHER_IHTA_RAY
#define INCLUDE_WATCHER_IHTA_RAY

#include <IHTA/3DMath/vector.h>
#include <glm/glm.hpp>

namespace IHTA::N3DMath
{
	struct IhtaRay
	{
		IhtaRay( const IHTA::N3DMath::IhtaVector& v3Origin, const IHTA::N3DMath::IhtaVector& v3Direction ) : m_origin( v3Origin ), m_direction( v3Direction ) {}

		IHTA::N3DMath::IhtaVector GetOrigin( ) const { return m_origin; }
		IHTA::N3DMath::IhtaVector GetDir( ) const { return m_direction; }

	private:
		IHTA::N3DMath::IhtaVector m_origin;
		IHTA::N3DMath::IhtaVector m_direction;
	};
} // namespace IHTA::N3DMath

#endif // INCLUDE_WATCHER_ITA_GEO_RAY