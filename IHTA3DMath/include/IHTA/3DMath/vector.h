/**
 * \file vector.h
 * \brief Header for the 3D vector class.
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

#ifndef INCLUDE_WATCHER_IHTA_VECTOR
#define INCLUDE_WATCHER_IHTA_VECTOR

#include <cmath>
#include <cstddef>
#include <glm/glm.hpp>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <type_traits>

// Optional conversion templates instantiate only in code using the real type.
// IHTA3DMath itself neither includes nor links ViSTA.
class VistaVector3D;

namespace IHTA::N3DMath
{
	/** GLM-backed spatial vector with VistaVector3D's homogeneous-coordinate API.
	 * Geometry acts on xyz; ordinary arithmetic preserves the left operand's w.
	 * The separate w keeps GetGLMVector() a mutable glm::vec3 reference.
	 */
	class IhtaVector
	{
	public:
		using value_type = float;

		/// Constructs a zero vector with a homogeneous coordinate of one.
		IhtaVector( ) : m_Data( 0.0f ), m_W( 1.0f ) {}
		/// Constructs a vector from its components and an optional homogeneous coordinate.
		IhtaVector( float x, float y, float z, float w = 1.0f ) : m_Data( x, y, z ), m_W( w ) {}
		/// Constructs a vector from a GLM three-component vector and an optional homogeneous coordinate.
		explicit IhtaVector( const glm::vec3& vector, float w = 1.0f ) : m_Data( vector ), m_W( w ) {}
		/// Constructs a vector from a GLM four-component vector.
		explicit IhtaVector( const glm::vec4& vector ) : m_Data( vector ), m_W( vector.w ) {}
		/// Constructs a vector from three values in an array.
		explicit IhtaVector( const float values[3] ) : IhtaVector( values[0], values[1], values[2] ) {}
		/// Constructs a vector from three double-precision values in an array.
		explicit IhtaVector( const double values[3] ) : IhtaVector( static_cast<float>( values[0] ), static_cast<float>( values[1] ), static_cast<float>( values[2] ) ) {}

		template<class T, std::enable_if_t<std::is_same_v<T, ::VistaVector3D>, int> = 0>
		IhtaVector( const T& vector ) : IhtaVector( vector[0], vector[1], vector[2], vector[3] )
		{
		}
		template<class T, std::enable_if_t<std::is_same_v<T, ::VistaVector3D>, int> = 0>
		operator T( ) const
		{
			return T( m_Data.x, m_Data.y, m_Data.z, m_W );
		}

		/// Returns a mutable component by index. Throws if index is greater than three.
		float& operator[]( std::size_t index )
		{
			if( index > 3 )
				throw std::out_of_range( "IhtaVector index out of range" );
			return index == 3 ? m_W : m_Data[static_cast<glm::length_t>( index )];
		}
		/// Returns a read-only component by index. Throws if index is greater than three.
		const float& operator[]( std::size_t index ) const
		{
			if( index > 3 )
				throw std::out_of_range( "IhtaVector index out of range" );
			return index == 3 ? m_W : m_Data[static_cast<glm::length_t>( index )];
		}

		/// Replaces the vector components and homogeneous coordinate.
		void SetValues( float x, float y, float z, float w = 1.0f )
		{
			m_Data = glm::vec3( x, y, z );
			m_W    = w;
		}
		/// Replaces the vector components using double-precision input.
		void SetValues( double x, double y, double z, double w = 1.0 )
		{
			m_Data = glm::vec3( x, y, z );
			m_W    = static_cast<float>( w );
		}
		/// Replaces the xyz components from an array and preserves the homogeneous coordinate.
		template<class T>
		void SetValues( const T values[3] )
		{
			m_Data = glm::vec3( values[0], values[1], values[2] );
		}
		/// Copies the xyz components into an array.
		template<class T>
		void GetValues( T values[3] ) const
		{
			GetValues( values[0], values[1], values[2] );
		}
		/// Copies the xyz components into separate output values.
		template<class T>
		void GetValues( T& x, T& y, T& z ) const
		{
			x = static_cast<T>( m_Data.x );
			y = static_cast<T>( m_Data.y );
			z = static_cast<T>( m_Data.z );
		}
		/// Copies all four components into separate output values.
		template<class T>
		void GetValues( T& x, T& y, T& z, T& w ) const
		{
			GetValues( x, y, z );
			w = static_cast<T>( m_W );
		}

		/// Returns the Euclidean length of the xyz components.
		float GetLength( ) const { return glm::length( m_Data ); }
		/// Returns the squared Euclidean length of the xyz components.
		float GetLengthSquared( ) const { return glm::dot( m_Data, m_Data ); }
		/// Normalizes the xyz components in place when the length is finite and nonzero.
		void Normalize( )
		{
			if( std::isfinite( 1.0f / GetLength( ) ) )
				m_Data = glm::normalize( m_Data );
		}
		/// Returns a normalized copy while preserving the homogeneous coordinate.
		IhtaVector GetNormalized( ) const { return std::isfinite( 1.0f / GetLength( ) ) ? IhtaVector( glm::normalize( m_Data ), m_W ) : IhtaVector( ); }
		/// Returns a normalized copy while preserving the homogeneous coordinate.
		IhtaVector Normalized( ) const { return GetNormalized( ); }
		/// Converts the vector to homogeneous coordinates in place.
		void Homogenize( )
		{
			if( m_W < std::numeric_limits<float>::epsilon( ) )
			{
				m_W = 0.0f;
				return;
			}
			m_Data /= m_W;
			m_W = 1.0f;
		}
		/// Returns a homogenized copy.
		IhtaVector GetHomogenized( ) const { return m_W < std::numeric_limits<float>::epsilon( ) ? *this : IhtaVector( m_Data / m_W ); }
		/// Returns a vector containing the absolute value of every component.
		IhtaVector GetAbsolute( ) const { return IhtaVector( glm::abs( m_Data ), glm::abs( m_W ) ); }
		/// Resets the vector to zero with a homogeneous coordinate of one.
		void SetToZeroVector( )
		{
			m_Data = glm::vec3( 0.0f );
			m_W    = 1.0f;
		}
		/// Returns whether the xyz components are all zero.
		bool GetIsZeroVector( ) const { return glm::all( glm::equal( m_Data, glm::vec3( 0.0f ) ) ); }
		/// Returns whether all components contain finite values.
		bool CheckForValidity( ) const { return !glm::any( glm::isnan( m_Data ) ) && !glm::any( glm::isinf( m_Data ) ) && std::isfinite( m_W ); }
		/// Returns the dot product of the xyz components.
		float Dot( const IhtaVector& other ) const { return glm::dot( m_Data, other.m_Data ); }
		/// Returns the cross product of the xyz components.
		IhtaVector Cross( const IhtaVector& other ) const { return IhtaVector( glm::cross( m_Data, other.m_Data ) ); }
		/// Linearly interpolates the xyz components by fraction.
		IhtaVector Interpolate( const IhtaVector& end, float fraction ) const { return IhtaVector( glm::mix( m_Data, end.m_Data, fraction ) ); }
		/// Returns the component-wise product of two vectors.
		IhtaVector ComponentWiseProduct( const IhtaVector& other ) const { return IhtaVector( m_Data * other.m_Data ); }
		/// Clamps each xyz component to the corresponding minimum and maximum.
		void ComponentWiseClamp( const IhtaVector& minimum, const IhtaVector& maximum ) { m_Data = glm::clamp( m_Data, minimum.m_Data, maximum.m_Data ); }
		/// Returns a copy with each xyz component clamped to the given range.
		IhtaVector GetComponentWiseClamp( const IhtaVector& minimum, const IhtaVector& maximum ) const
		{
			return IhtaVector( glm::clamp( m_Data, minimum.m_Data, maximum.m_Data ), m_W );
		}

		IhtaVector operator-( ) const { return IhtaVector( -m_Data, m_W ); }
		IhtaVector operator+( const IhtaVector& other ) const { return IhtaVector( m_Data + other.m_Data, m_W ); }
		IhtaVector operator-( const IhtaVector& other ) const { return IhtaVector( m_Data - other.m_Data, m_W ); }
		IhtaVector operator*( float scalar ) const { return IhtaVector( m_Data * scalar, m_W ); }
		IhtaVector operator/( float scalar ) const { return IhtaVector( m_Data / scalar, m_W ); }
		float operator*( const IhtaVector& other ) const { return Dot( other ); }
		friend IhtaVector operator*( float scalar, const IhtaVector& vector ) { return vector * scalar; }
		IhtaVector& operator+=( const IhtaVector& other )
		{
			m_Data += other.m_Data;
			return *this;
		}
		IhtaVector& operator-=( const IhtaVector& other )
		{
			m_Data -= other.m_Data;
			return *this;
		}
		IhtaVector& operator*=( float scalar )
		{
			m_Data *= scalar;
			return *this;
		}
		IhtaVector& operator/=( float scalar )
		{
			m_Data /= scalar;
			return *this;
		}
		bool operator==( const IhtaVector& other ) const { return glm::all( glm::equal( m_Data, other.m_Data ) ) && m_W == other.m_W; }
		bool operator!=( const IhtaVector& other ) const { return !( *this == other ); }

		/// Returns a mutable reference to the underlying GLM xyz vector.
		glm::vec3& GetGLMVector( ) { return m_Data; }
		/// Returns a read-only reference to the underlying GLM xyz vector.
		const glm::vec3& GetGLMVector( ) const { return m_Data; }
		/// Converts the xyz components to a GLM vector.
		operator glm::vec3( ) const { return m_Data; }
		/// Writes the vector as `(x, y, z | w)`.
		friend std::ostream& operator<<( std::ostream& stream, const IhtaVector& vector )
		{
			return stream << "(" << vector[0] << ", " << vector[1] << ", " << vector[2] << " | " << vector[3] << ")";
		}

	private:
		glm::vec3 m_Data;
		float m_W;
	};

	using IhtaVector3D = IhtaVector;

} // namespace IHTA::N3DMath

using IhtaVector   = IHTA::N3DMath::IhtaVector;
using IhtaVector3D = IHTA::N3DMath::IhtaVector3D;

#endif
