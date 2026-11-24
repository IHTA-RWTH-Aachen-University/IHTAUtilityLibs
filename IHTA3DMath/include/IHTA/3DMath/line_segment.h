/**
 * \file line_segment.h
 * \brief Header for the line segment class.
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

#ifndef INCLUDE_WATCHER_IHTA_LINE_SEGMENT
#define INCLUDE_WATCHER_IHTA_LINE_SEGMENT

#include <IHTA/3DMath/vector.h>

namespace IHTA::N3DMath
{
	class IhtaLineSegment
	{
	public:
		IhtaLineSegment( const IhtaVector& start, const IhtaVector& end ) : m_Start( start ), m_End( end ) {}
		float GetLength( ) const { return ( m_End - m_Start ).GetLength( ); }

		/** Contact is only modified on success. Parallel, coplanar and zero-length
		 * segments return false. Epsilon follows ViSTA's determinant, barycentric
		 * and distance tests; it must be nonnegative.
		 */
		bool IntersectionTriangle( const IhtaVector& a, const IhtaVector& b, const IhtaVector& c, IhtaVector& contact, float epsilon = 0.00001f ) const
		{
			const float length = GetLength( );
			if( length == 0.0f )
				return false;
			const IhtaVector direction = ( m_End - m_Start ) / length;
			const IhtaVector e1 = b - a, e2 = c - a;
			const IhtaVector p      = direction.Cross( e2 );
			const float determinant = e1.Dot( p );
			if( determinant == 0.0f || std::abs( determinant ) < epsilon )
				return false;
			const IhtaVector s  = m_Start - a;
			const float inverse = 1.0f / determinant;
			const float u       = inverse * s.Dot( p );
			if( u < -epsilon || u > 1.0f + epsilon )
				return false;
			const IhtaVector q = s.Cross( e1 );
			const float v      = inverse * direction.Dot( q );
			if( v < -epsilon || u + v > 1.0f + epsilon )
				return false;
			const float distance = inverse * e2.Dot( q );
			if( distance < -epsilon || distance > length + epsilon )
				return false;
			contact = distance * direction + m_Start;
			return true;
		}

		IhtaVector GetPointByParameter( const float paramT ) const { return m_Start + paramT * ( m_End - m_Start ); }

	private:
		IhtaVector m_Start, m_End;
	};


} // namespace IHTA::N3DMath

#endif
