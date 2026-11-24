/**
 * \file plane.h
 * \brief Header for the plane class.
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

#ifndef INCLUDE_WATCHER_IHTA_PLANE
#define INCLUDE_WATCHER_IHTA_PLANE

#include <IHTA/3DMath/line_segment.h>
#include <IHTA/3DMath/ray.h>
#include <IHTA/3DMath/vector.h>
#include <cmath>
#include <limits>

namespace IHTA::N3DMath
{
	struct IhtaPlane
	{
		void SetOrigin( const IHTA::N3DMath::IhtaVector& origin ) { m_origin = origin; }
		void SetNormVector( const IHTA::N3DMath::IhtaVector& vNormVector ) { m_normVector = vNormVector.GetNormalized( ); }

		IHTA::N3DMath::IhtaVector GetNormVector( ) const { return m_normVector; }
		IHTA::N3DMath::IhtaVector GetOrigin( ) const { return m_origin; }

		IHTA::N3DMath::IhtaVector CalcNearestPointOnPlane( const IHTA::N3DMath::IhtaVector& v3Point ) const { return v3Point - CalcDistance( v3Point ) * m_normVector; }

		bool CalcIntersectionPoint( const IHTA::N3DMath::IhtaRay& rRay, IHTA::N3DMath::IhtaVector& v3IntersectionPoint ) const
		{
			float lambda;
			if( !CalcIntersection( rRay, lambda ) )
				return false;
			v3IntersectionPoint = rRay.GetOrigin( ) + lambda * rRay.GetDir( );
			return true;
		}


		bool CalcIntersection( const IHTA::N3DMath::IhtaRay& rRay, float& fLambda ) const
		{
			const float denominator = m_normVector.Dot( rRay.GetDir( ) );
			if( std::abs( denominator ) <= std::numeric_limits<float>::epsilon( ) )
				return false;
			fLambda = m_normVector.Dot( m_origin - rRay.GetOrigin( ) ) / denominator;
			return true;
		}
		bool CalcIntersection( const IHTA::N3DMath::IhtaLineSegment& rLineSegment, float& fLambda ) const
		{
			const IHTA::N3DMath::IhtaVector start     = rLineSegment.GetPointByParameter( 0.0f );
			const IHTA::N3DMath::IhtaVector direction = rLineSegment.GetPointByParameter( 1.0f ) - start;
			const float denominator                   = m_normVector.Dot( direction );
			if( std::abs( denominator ) <= std::numeric_limits<float>::epsilon( ) )
				return false;
			fLambda = m_normVector.Dot( m_origin - start ) / denominator;
			return fLambda >= 0.0f && fLambda <= 1.0f;
		}

		float CalcDistance( const IHTA::N3DMath::IhtaVector& v3Point ) const { return m_normVector.Dot( v3Point - m_origin ); }

	private:
		IHTA::N3DMath::IhtaVector m_origin;
		IHTA::N3DMath::IhtaVector m_normVector;
	};
} // namespace IHTA::N3DMath

#endif // INCLUDE_WATCHER_ITA_GEO_RAY