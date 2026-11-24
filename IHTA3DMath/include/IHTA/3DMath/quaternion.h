/**
 * \file quaternion.h
 * \brief Header-only quaternion, Euler-angle and axis-angle types backed by GLM.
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

#ifndef INCLUDE_WATCHER_IHTA_QUATERNION
#define INCLUDE_WATCHER_IHTA_QUATERNION

#include "vector.h"

#include <glm/gtc/quaternion.hpp>

class VistaQuaternion;
class VistaAxisAndAngle;
struct VistaEulerAngles;

namespace IHTA::N3DMath
{
	/** @brief Three Euler angles in radians, retaining ViSTA-compatible member names.
	 * Values a, b and c map directly to GLM's Euler-vector x, y and z components.
	 * The constructor's roll/pitch/yaw parameter names are legacy names; the
	 * conversion convention is defined by glm::quat(vec3) and glm::eulerAngles.
	 */
	struct IhtaEulerAngles
	{
		/** @brief Construct Euler components a, b and c from radians; defaults to zero. */
		IhtaEulerAngles( float roll = 0.0f, float pitch = 0.0f, float yaw = 0.0f ) : a( roll ), b( pitch ), c( yaw ) {}
		/** @brief Copy the three components from a VistaEulerAngles instance. */
		template<class T, std::enable_if_t<std::is_same_v<T, ::VistaEulerAngles>, int> = 0>
		IhtaEulerAngles( const T& angles ) : a( angles.a )
		                                   , b( angles.b )
		                                   , c( angles.c )
		{
		}
		/** @brief Convert to VistaEulerAngles without changing component order or units. */
		template<class T, std::enable_if_t<std::is_same_v<T, ::VistaEulerAngles>, int> = 0>
		operator T( ) const
		{
			return T( a, b, c );
		}
		/** @brief Euler components in radians, corresponding to GLM Euler-vector x, y and z. */
		float a, b, c;
	};

	/** @brief Rotation axis and angle in radians, with ViSTA-compatible member names.
	 * The axis/angle constructor normalizes a nonzero axis. Public member writes
	 * and conversion from ViSTA do not enforce normalization.
	 */
	class IhtaAxisAndAngle
	{
	public:
		/** @brief Construct the neutral representation: positive Z axis and zero radians. */
		IhtaAxisAndAngle( ) : m_v3Axis( 0.0f, 0.0f, 1.0f ), m_fAngle( 0.0f ) {}
		/** @brief Normalize the supplied axis and store angle in radians. Supply a nonzero axis for a rotation. */
		explicit IhtaAxisAndAngle( const IhtaVector& axis, float angle ) : m_v3Axis( axis ), m_fAngle( angle ) { m_v3Axis.Normalize( ); }
		/** @brief Copy a VistaAxisAndAngle without normalizing its axis. */
		template<class T, std::enable_if_t<std::is_same_v<T, ::VistaAxisAndAngle>, int> = 0>
		IhtaAxisAndAngle( const T& rotation ) : m_v3Axis( rotation.m_v3Axis )
		                                      , m_fAngle( rotation.m_fAngle )
		{
		}
		/** @brief Convert to VistaAxisAndAngle using its axis/angle constructor. */
		template<class T, std::enable_if_t<std::is_same_v<T, ::VistaAxisAndAngle>, int> = 0>
		operator T( ) const
		{
			return T( m_v3Axis, m_fAngle );
		}
		/** @brief Rotation axis; keep normalized when constructing a quaternion from this object. */
		IhtaVector m_v3Axis;
		/** @brief Rotation angle in radians. */
		float m_fAngle;
	};

	/** @brief Single-precision quaternion with ViSTA-compatible component ordering.
	 * Constructors, indexing and arrays use (x,y,z,w), where w is the scalar part.
	 * GLM's scalar constructor instead takes (w,x,y,z). The default is identity.
	 *
	 * Use Rotate() to rotate a vector. Multiplying a quaternion and a vector
	 * produces a quaternion Hamilton product, not a rotated vector. Unary minus
	 * returns the inverse, rather than negating the four components.
	 *
	 * Component setters and arithmetic do not normalize automatically. Use unit
	 * quaternions for pure rotations and interpolation. Optional ViSTA conversion
	 * templates require the corresponding ViSTA definition only when instantiated.
	 */
	class IhtaQuaternion
	{
	public:
		/** @brief Scalar type used for stored quaternion components. */
		using value_type = float;

		/** @brief Construct the identity quaternion (x,y,z,w) = (0,0,0,1). */
		IhtaQuaternion( ) : m_Data( 1.0f, 0.0f, 0.0f, 0.0f ) {}
		/** @brief Store components in (x,y,z,w) order without normalization. */
		IhtaQuaternion( float x, float y, float z, float w ) : m_Data( w, x, y, z ) {}
		/** @brief Copy a GLM quaternion without normalization or component reordering. */
		explicit IhtaQuaternion( const glm::quat& quaternion ) : m_Data( quaternion ) {}
		/** @brief Convert an orthonormal rotation matrix using glm::quat_cast; scaling/shear are not removed. */
		explicit IhtaQuaternion( const glm::mat3& rotation ) : m_Data( glm::quat_cast( rotation ) ) {}
		/** @brief Convert the rotation part of a matrix using glm::quat_cast; supply an orthonormal rotation. */
		explicit IhtaQuaternion( const glm::mat4& rotation ) : m_Data( glm::quat_cast( rotation ) ) {}
		/** @brief Read four float components in (x,y,z,w) order. The array must contain at least four elements. */
		explicit IhtaQuaternion( const float values[4] ) : IhtaQuaternion( values[0], values[1], values[2], values[3] ) {}
		/** @brief Read four (x,y,z,w) components, narrowing each to float. */
		explicit IhtaQuaternion( const double values[4] )
		    : IhtaQuaternion( static_cast<float>( values[0] ), static_cast<float>( values[1] ), static_cast<float>( values[2] ), static_cast<float>( values[3] ) )
		{
		}
		/** @brief Construct from radians and a normalized rotation axis; does not normalize the axis here. */
		IhtaQuaternion( const IhtaAxisAndAngle& rotation ) : m_Data( glm::angleAxis( rotation.m_fAngle, rotation.m_v3Axis.GetGLMVector( ) ) ) {}
		/** @brief Construct using glm::quat(vec3(a,b,c)); all Euler components are radians. */
		IhtaQuaternion( const IhtaEulerAngles& angles ) : m_Data( glm::vec3( angles.a, angles.b, angles.c ) ) {}
		/** @brief Construct a rotation from one direction to another. Normalizes nonzero directions; returns identity if either is zero. Vector w is ignored. */
		explicit IhtaQuaternion( const IhtaVector& from, const IhtaVector& to ) : IhtaQuaternion( )
		{
			// A zero direction has no rotation. GLM handles aligned/opposed nonzero
			// directions without a second implementation of the rotation algorithm.
			if( from.GetIsZeroVector( ) || to.GetIsZeroVector( ) )
				return;
			m_Data = glm::quat( glm::normalize( from.GetGLMVector( ) ), glm::normalize( to.GetGLMVector( ) ) );
		}
		/** @brief Copy a VistaQuaternion through its (x,y,z,w) indexing API. */
		template<class T, std::enable_if_t<std::is_same_v<T, ::VistaQuaternion>, int> = 0>
		IhtaQuaternion( const T& quaternion ) : IhtaQuaternion( quaternion[0], quaternion[1], quaternion[2], quaternion[3] )
		{
		}
		/** @brief Convert to VistaQuaternion in (x,y,z,w) constructor order. */
		template<class T, std::enable_if_t<std::is_same_v<T, ::VistaQuaternion>, int> = 0>
		operator T( ) const
		{
			return T( m_Data.x, m_Data.y, m_Data.z, m_Data.w );
		}

		/** @brief Access a mutable component: 0=x, 1=y, 2=z, 3=w. @throws std::out_of_range for indices greater than 3. */
		float& operator[]( std::size_t index )
		{
			// Do not rely on GLM's configurable quaternion storage/index order.
			switch( index )
			{
				case 0:
					return m_Data.x;
				case 1:
					return m_Data.y;
				case 2:
					return m_Data.z;
				case 3:
					return m_Data.w;
				default:
					throw std::out_of_range( "IhtaQuaternion index out of range" );
			}
		}
		/** @brief Access a const component in (x,y,z,w) order. @throws std::out_of_range for indices greater than 3. */
		const float& operator[]( std::size_t index ) const
		{
			switch( index )
			{
				case 0:
					return m_Data.x;
				case 1:
					return m_Data.y;
				case 2:
					return m_Data.z;
				case 3:
					return m_Data.w;
				default:
					throw std::out_of_range( "IhtaQuaternion index out of range" );
			}
		}
		/** @brief Read four (x,y,z,w) values, converting each to float; no normalization is performed. */
		template<class T>
		void SetValues( const T values[4] )
		{
			m_Data = glm::quat( static_cast<float>( values[3] ), static_cast<float>( values[0] ), static_cast<float>( values[1] ), static_cast<float>( values[2] ) );
		}
		/** @brief Set (x,y,z,w) components without normalization. */
		void SetValues( float x, float y, float z, float w ) { m_Data = glm::quat( w, x, y, z ); }
		/** @brief Write four (x,y,z,w) values converted to T. The output array must have at least four elements. */
		template<class T>
		void GetValues( T values[4] ) const
		{
			values[0] = static_cast<T>( m_Data.x );
			values[1] = static_cast<T>( m_Data.y );
			values[2] = static_cast<T>( m_Data.z );
			values[3] = static_cast<T>( m_Data.w );
		}

		/** @brief Return the Euclidean norm of all four components. */
		float GetLength( ) const { return glm::length( m_Data ); }
		/** @brief Return the squared norm of all four components. */
		float GetLengthSquared( ) const { return glm::dot( m_Data, m_Data ); }
		/** @brief Return the four-component dot product with another quaternion. */
		float Dot( const IhtaQuaternion& other ) const { return glm::dot( m_Data, other.m_Data ); }
		/** @brief Normalize in place using GLM; callers must supply a finite, nonzero norm. */
		void Normalize( ) { m_Data = glm::normalize( m_Data ); }
		/** @brief Return a normalized copy; callers must supply a finite, nonzero norm. */
		IhtaQuaternion GetNormalized( ) const { return IhtaQuaternion( glm::normalize( m_Data ) ); }
		/** @brief Alias for GetNormalized(). */
		IhtaQuaternion Normalized( ) const { return GetNormalized( ); }
		/** @brief Reset to the identity quaternion (0,0,0,1) in public component order. */
		void SetToNeutralQuaternion( ) { m_Data = glm::quat( 1.0f, 0.0f, 0.0f, 0.0f ); }
		// GLM's inverse also handles non-unit quaternions correctly.
		/** @brief Replace this quaternion with conjugate(q)/squared_norm(q). Requires a nonzero norm; unit length is not required. */
		void Invert( ) { m_Data = glm::inverse( m_Data ); }
		/** @brief Return the multiplicative inverse; requires a nonzero norm. */
		IhtaQuaternion GetInverted( ) const { return IhtaQuaternion( glm::inverse( m_Data ) ); }
		/** @brief Negate x, y and z in place, leaving w unchanged. */
		void ComplexConjugate( ) { m_Data = glm::conjugate( m_Data ); }
		/** @brief Return the conjugate without modifying this object. */
		IhtaQuaternion GetComplexConjugated( ) const { return IhtaQuaternion( glm::conjugate( m_Data ) ); }
		/** @brief Return true when all components are finite. Does not check unit length or reject the zero quaternion. */
		bool CheckForValidity( ) const
		{
			const glm::vec4 components( m_Data.x, m_Data.y, m_Data.z, m_Data.w );
			return !glm::any( glm::isnan( components ) ) && !glm::any( glm::isinf( components ) );
		}
		/** @brief Extract an axis and angle in radians from a unit quaternion. If the vector-part length is below float epsilon, return positive Z and zero angle. */
		IhtaAxisAndAngle GetAxisAndAngle( ) const
		{
			if( glm::length( glm::vec3( m_Data.x, m_Data.y, m_Data.z ) ) < std::numeric_limits<float>::epsilon( ) )
				return IhtaAxisAndAngle( );
			return IhtaAxisAndAngle( IhtaVector( glm::axis( m_Data ) ), glm::angle( m_Data ) );
		}
		/** @brief Return glm::eulerAngles() in radians, mapped from x/y/z to a/b/c. Use a unit quaternion. */
		IhtaEulerAngles GetAngles( ) const
		{
			const glm::vec3 angles = glm::eulerAngles( m_Data );
			return IhtaEulerAngles( angles.x, angles.y, angles.z );
		}
		/** @brief Write the same a/b/c values as GetAngles() to the legacy roll/pitch/yaw output parameters. */
		void GetAngles( float& roll, float& pitch, float& yaw ) const
		{
			const IhtaEulerAngles angles = GetAngles( );
			roll                         = angles.a;
			pitch                        = angles.b;
			yaw                          = angles.c;
		}
		/** @brief Return the xyz part of q*(vector.xyz,0)*conjugate(q). Input w is ignored; output w is 1. A nonunit q also scales by its squared norm. */
		IhtaVector Rotate( const IhtaVector& vector ) const
		{
			const glm::quat rotated = m_Data * glm::quat( 0.0f, vector.GetGLMVector( ) ) * glm::conjugate( m_Data );
			return IhtaVector( rotated.x, rotated.y, rotated.z );
		}
		/** @brief Interpolate unit quaternions along GLM's shortest spherical path. Fraction 0 selects this rotation and 1 selects end; the fraction is not clamped. */
		IhtaQuaternion Slerp( const IhtaQuaternion& end, float fraction ) const { return IhtaQuaternion( glm::slerp( m_Data, end.m_Data, fraction ) ); }
		/** @brief Return 1 for exact component equality, -1 for exact equality to the component-negated other quaternion, otherwise 0. No tolerance is applied. */
		int Compare( const IhtaQuaternion& other ) const
		{
			if( *this == other )
				return 1;
			return glm::all( glm::equal( m_Data, -other.m_Data ) ) ? -1 : 0;
		}
		/** @brief Rotate the local forward direction (0,0,-1) using Rotate(). */
		IhtaVector GetViewDir( ) const { return Rotate( IhtaVector( 0.0f, 0.0f, -1.0f, 0.0f ) ); }
		/** @brief Rotate the local up direction (0,1,0) using Rotate(). */
		IhtaVector GetUpDir( ) const { return Rotate( IhtaVector( 0.0f, 1.0f, 0.0f, 0.0f ) ); }
		/** @brief Construct a right-handed camera orientation from forward and up. Inputs must be unit and perpendicular; no normalization or orthogonalization is
		 * performed. Their w components are ignored. */
		void SetFromViewAndUpDir( const IhtaVector& view, const IhtaVector& up )
		{
			const glm::vec3 z = -view.GetGLMVector( );
			m_Data            = glm::quat_cast( glm::mat3( glm::cross( up.GetGLMVector( ), z ), up.GetGLMVector( ), z ) );
		}

		/** @brief Return the component-wise sum; does not normalize. */
		IhtaQuaternion operator+( const IhtaQuaternion& other ) const { return IhtaQuaternion( m_Data + other.m_Data ); }
		/** @brief Return the component-wise difference; does not normalize. */
		IhtaQuaternion operator-( const IhtaQuaternion& other ) const { return IhtaQuaternion( m_Data - other.m_Data ); }
		/** @brief Return the Hamilton product this*other. For unit rotations, other is applied first. */
		IhtaQuaternion operator*( const IhtaQuaternion& other ) const { return IhtaQuaternion( m_Data * other.m_Data ); }
		/** @brief Return this*(vector.xyz,0) as a quaternion. Ignores vector w; use Rotate() for spatial rotation. */
		IhtaQuaternion operator*( const IhtaVector& vector ) const { return IhtaQuaternion( m_Data * glm::quat( 0.0f, vector.GetGLMVector( ) ) ); }
		/** @brief Return (vector.xyz,0)*quaternion, preserving Hamilton-product operand order. */
		friend IhtaQuaternion operator*( const IhtaVector& vector, const IhtaQuaternion& quaternion )
		{
			return IhtaQuaternion( glm::quat( 0.0f, vector.GetGLMVector( ) ) * quaternion.m_Data );
		}
		/** @brief Multiply all four components by a scalar. */
		IhtaQuaternion operator*( float scalar ) const { return IhtaQuaternion( m_Data * scalar ); }
		/** @brief Divide all four components by a nonzero scalar. */
		IhtaQuaternion operator/( float scalar ) const { return IhtaQuaternion( m_Data / scalar ); }
		/** @brief Multiply all four components by a scalar from the left. */
		friend IhtaQuaternion operator*( float scalar, const IhtaQuaternion& quaternion ) { return quaternion * scalar; }
		/** @brief Add components in place and return this object. */
		IhtaQuaternion& operator+=( const IhtaQuaternion& other )
		{
			m_Data += other.m_Data;
			return *this;
		}
		/** @brief Subtract components in place and return this object. */
		IhtaQuaternion& operator-=( const IhtaQuaternion& other )
		{
			m_Data -= other.m_Data;
			return *this;
		}
		/** @brief Replace this with this*other (Hamilton product) and return this object. */
		IhtaQuaternion& operator*=( const IhtaQuaternion& other )
		{
			m_Data *= other.m_Data;
			return *this;
		}
		/** @brief Scale components in place and return this object. */
		IhtaQuaternion& operator*=( float scalar )
		{
			m_Data *= scalar;
			return *this;
		}
		/** @brief Divide components by a nonzero scalar in place and return this object. */
		IhtaQuaternion& operator/=( float scalar )
		{
			m_Data /= scalar;
			return *this;
		}
		// VistaQuaternion uses unary minus for the inverse rotation.
		/** @brief Return the inverse, following ViSTA's unary-minus convention. This is not component-wise negation; requires nonzero norm. */
		IhtaQuaternion operator-( ) const { return GetInverted( ); }
		/** @brief Compare all four components exactly; q and -q are not treated as equal rotations. */
		bool operator==( const IhtaQuaternion& other ) const { return glm::all( glm::equal( m_Data, other.m_Data ) ); }
		/** @brief Return the negation of exact component equality. */
		bool operator!=( const IhtaQuaternion& other ) const { return !( *this == other ); }
		/** @brief Access the underlying GLM quaternion by mutable reference; writes do not enforce normalization. */
		glm::quat& GetGLMQuat( ) { return m_Data; }
		/** @brief Access the underlying GLM quaternion by const reference. */
		const glm::quat& GetGLMQuat( ) const { return m_Data; }
		/** @brief Return a copy of the underlying GLM quaternion. */
		operator glm::quat( ) const { return m_Data; }
		/** @brief Write components in the form (x, y, z | w). */
		friend std::ostream& operator<<( std::ostream& stream, const IhtaQuaternion& quaternion )
		{
			return stream << "(" << quaternion[0] << ", " << quaternion[1] << ", " << quaternion[2] << " | " << quaternion[3] << ")";
		}

	private:
		glm::quat m_Data;
	};

	using AxisAndAngle = IhtaAxisAndAngle;
	using EulerAngles  = IhtaEulerAngles;
	using Quaternion   = IhtaQuaternion;

} // namespace IHTA::N3DMath

using IhtaAxisAndAngle = IHTA::N3DMath::IhtaAxisAndAngle;
using IhtaEulerAngles  = IHTA::N3DMath::IhtaEulerAngles;
using IhtaQuaternion   = IHTA::N3DMath::IhtaQuaternion;

#endif
