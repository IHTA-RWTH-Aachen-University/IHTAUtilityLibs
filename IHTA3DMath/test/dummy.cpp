#include <IHTA/3DMath/3d_math.h>
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <glm/gtc/quaternion.hpp>

#include <cmath>
#include <limits>
#include <stdexcept>
#include <type_traits>

using namespace IHTA::N3DMath;

namespace
{
	// GLM is the reference, not the subject under test
	void CheckScalar( float actual, float expected )
	{
		REQUIRE_THAT( actual, Catch::Matchers::WithinAbs( expected, 2.0e-5f ) );
	}
	void CheckVector( const IhtaVector& actual, const glm::vec3& expected, float w = 1.0f )
	{
		for( int i = 0; i < 3; ++i )
		{
			CAPTURE( i );
			CheckScalar( actual[i], expected[i] );
		}
		REQUIRE( actual[3] == w );
	}
	void CheckQuaternion( const IhtaQuaternion& actual, const glm::quat& expected )
	{
		// GLM's constructor is wxyz; the wrapper's public indexing is xyzw. (because we migrated from VistaQuaternion, which is xyzw. This was kept for compatibility with existing code.)
		CheckScalar( actual[0], expected.x );
		CheckScalar( actual[1], expected.y );
		CheckScalar( actual[2], expected.z );
		CheckScalar( actual[3], expected.w );
	}
}

TEST_CASE( "Vector construction and access", "[IHTA3DMath][vector][contract]" )
{
	STATIC_REQUIRE( std::is_same_v<IhtaVector, IhtaVector3D> );
	CheckVector( IhtaVector( ), glm::vec3( 0 ) );
	const glm::vec3 expected( -2, 3, 7 );
	CheckVector( IhtaVector( -2, 3, 7, 9 ), expected, 9 );
	CheckVector( IhtaVector( expected, 9 ), expected, 9 );
	CheckVector( IhtaVector( glm::vec4( expected, 9 ) ), expected, 9 );
	const float floats[] = { -2, 3, 7 };
	const double doubles[] = { -2, 3, 7 };
	CheckVector( IhtaVector( floats ), expected );
	CheckVector( IhtaVector( doubles ), expected );

	IhtaVector value( 0, 0, 0, 9 );
	value.SetValues( floats );
	CheckVector( value, expected, 9 );
	value.SetValues( doubles );
	CheckVector( value, expected, 9 );
	float output[] = { 0, 0, 0, 99 };
	value.GetValues( output );
	for( int i = 0; i < 3; ++i ) REQUIRE( output[i] == expected[i] );
	REQUIRE( output[3] == 99 ); // Array access writes xyz only.
	value.SetValues( 4.0, 5.0, 6.0, 8.0 );
	CheckVector( value, glm::vec3( 4, 5, 6 ), 8 );
	value.SetValues( -2.0f, 3.0f, 7.0f );
	CheckVector( value, expected ); // Scalar setter defaults w to one.
	value[1] = 11;
	REQUIRE( value.GetGLMVector( ).y == 11 );
	value.GetGLMVector( ).z = 13;
	REQUIRE( value[2] == 13 );
	const IhtaVector& constant = value;
	REQUIRE( constant.GetGLMVector( ) == glm::vec3( -2, 11, 13 ) );
	REQUIRE( static_cast<glm::vec3>( constant ) == constant.GetGLMVector( ) );
	REQUIRE_THROWS_AS( value[4], std::out_of_range );
	REQUIRE_THROWS_AS( constant[4], std::out_of_range );
}

TEST_CASE( "Vector arithmetic matches the corresponding GLM operators", "[IHTA3DMath][vector][glm]" )
{
	const glm::vec3 a( -2, 3, 7 ), b( 5, -4, 2 );
	const IhtaVector lhs( a, 9 ), rhs( b, 11 );
	CheckVector( lhs + rhs, a + b, 9 );
	CheckVector( lhs - rhs, a - b, 9 );
	CheckVector( -lhs, -a, 9 );
	CheckVector( lhs * 2.5f, a * 2.5f, 9 );
	CheckVector( 2.5f * lhs, 2.5f * a, 9 );
	CheckVector( lhs / 2.5f, a / 2.5f, 9 );
	CheckScalar( lhs * rhs, glm::dot( a, b ) );

	// Reset and check each compound operation independently: inverse mistakes
	// must not cancel out in a +=/-= or *= and /= sequence.
	auto value = lhs;
	REQUIRE( &( value += rhs ) == &value );
	CheckVector( value, a + b, 9 );
	value = lhs;
	REQUIRE( &( value -= rhs ) == &value );
	CheckVector( value, a - b, 9 );
	value = lhs;
	REQUIRE( &( value *= 2.5f ) == &value );
	CheckVector( value, a * 2.5f, 9 );
	value = lhs;
	REQUIRE( &( value /= 2.5f ) == &value );
	CheckVector( value, a / 2.5f, 9 );
}

TEST_CASE( "Vector methods select the intended GLM operation and arguments", "[IHTA3DMath][vector][glm]" )
{
	const glm::vec3 a( -2, 3, 7 ), b( 5, -4, 2 );
	const IhtaVector lhs( a, -9 ), rhs( b, 11 );
	CheckScalar( lhs.GetLength( ), glm::length( a ) );
	CheckScalar( lhs.GetLengthSquared( ), glm::dot( a, a ) );
	CheckScalar( lhs.Dot( rhs ), glm::dot( a, b ) );
	CheckVector( lhs.Cross( rhs ), glm::cross( a, b ) );
	CheckVector( lhs.ComponentWiseProduct( rhs ), a * b );
	CheckVector( lhs.Interpolate( rhs, 0.23f ), glm::mix( a, b, 0.23f ) );
	CheckVector( lhs.GetAbsolute( ), glm::abs( a ), 9 );
	CheckVector( lhs.GetNormalized( ), glm::normalize( a ), -9 );
	CheckVector( lhs.Normalized( ), glm::normalize( a ), -9 );
	CheckVector( lhs, a, -9 ); // Copy-returning methods leave the input alone.
	auto normalized = lhs;
	normalized.Normalize( );
	CheckVector( normalized, glm::normalize( a ), -9 );
	const glm::vec3 low( -1, -2, 1 ), high( 4, 6, 5 );
	CheckVector( lhs.GetComponentWiseClamp( IhtaVector( low ), IhtaVector( high ) ), glm::clamp( a, low, high ), -9 );
	auto clamped = lhs;
	clamped.ComponentWiseClamp( IhtaVector( low ), IhtaVector( high ) );
	CheckVector( clamped, glm::clamp( a, low, high ), -9 );
}

TEST_CASE( "Vector zero and homogeneous policies are owned by the wrapper", "[IHTA3DMath][vector][contract]" )
{
	IhtaVector zero( 0, 0, 0, 7 );
	REQUIRE( zero.GetIsZeroVector( ) );
	REQUIRE_FALSE( IhtaVector( 0, 1, 0 ).GetIsZeroVector( ) );
	CheckVector( zero.GetNormalized( ), glm::vec3( 0 ) );
	zero.Normalize( ); // Do not call GLM normalize on a zero vector.
	CheckVector( zero, glm::vec3( 0 ), 7 );
	IhtaVector value( 2, 4, 6, 2 );
	CheckVector( value.GetHomogenized( ), glm::vec3( 2, 4, 6 ) / 2.0f );
	REQUIRE( value[3] == 2 );
	value.Homogenize( );
	CheckVector( value, glm::vec3( 1, 2, 3 ) );
	for( float w : { 0.0f, -2.0f } )
	{
		IhtaVector direction( 2, 4, 6, w );
		CheckVector( direction.GetHomogenized( ), glm::vec3( 2, 4, 6 ), w );
		direction.Homogenize( );
		CheckVector( direction, glm::vec3( 2, 4, 6 ), 0 );
	}
	value.SetToZeroVector( );
	CheckVector( value, glm::vec3( 0 ) );
}

TEST_CASE( "Quaternion construction and access translate xyzw to GLM wxyz", "[IHTA3DMath][quaternion][contract]" )
{
	const glm::quat expected( 4, 1, -2, 3 );
	CheckQuaternion( IhtaQuaternion( ), glm::quat( 1, 0, 0, 0 ) );
	CheckQuaternion( IhtaQuaternion( 1, -2, 3, 4 ), expected );
	CheckQuaternion( IhtaQuaternion( expected ), expected );
	const float floats[] = { 1, -2, 3, 4 };
	const double doubles[] = { 1, -2, 3, 4 };
	CheckQuaternion( IhtaQuaternion( floats ), expected );
	CheckQuaternion( IhtaQuaternion( doubles ), expected );
	IhtaQuaternion value;
	value.SetValues( floats );
	CheckQuaternion( value, expected );
	value.SetValues( doubles );
	CheckQuaternion( value, expected );
	value.SetValues( 5, 6, 7, 8 );
	double output[4];
	value.GetValues( output );
	for( int i = 0; i < 4; ++i ) REQUIRE( output[i] == i + 5 );
	value[0] = -3;
	REQUIRE( value.GetGLMQuat( ).x == -3 );
	value.GetGLMQuat( ).w = 11;
	REQUIRE( value[3] == 11 );
	const IhtaQuaternion& constant = value;
	REQUIRE( constant.GetGLMQuat( ) == glm::quat( 11, -3, 6, 7 ) );
	REQUIRE( static_cast<glm::quat>( constant ) == constant.GetGLMQuat( ) );
	REQUIRE_THROWS_AS( value[4], std::out_of_range );
	REQUIRE_THROWS_AS( constant[4], std::out_of_range );
	value.SetToNeutralQuaternion( );
	CheckQuaternion( value, glm::quat( 1, 0, 0, 0 ) );
}

TEST_CASE( "Quaternion construction delegates angle direction and matrix conversions to GLM", "[IHTA3DMath][quaternion][glm]" )
{
	const glm::vec3 axis( 1, -2, 3 );
	const IhtaAxisAndAngle axisAngle( IhtaVector( axis ), 0.73f );
	CheckVector( axisAngle.m_v3Axis, glm::normalize( axis ) );
	REQUIRE( axisAngle.m_fAngle == 0.73f );
	const glm::quat expected = glm::angleAxis( 0.73f, glm::normalize( axis ) );
	const IhtaQuaternion rotation( axisAngle );
	CheckQuaternion( rotation, expected );
	CheckQuaternion( IhtaQuaternion( glm::mat3_cast( expected ) ), glm::quat_cast( glm::mat3_cast( expected ) ) );
	CheckQuaternion( IhtaQuaternion( glm::mat4_cast( expected ) ), glm::quat_cast( glm::mat4_cast( expected ) ) );
	const glm::vec3 angles( 0.3f, -0.4f, 0.7f );
	CheckQuaternion( IhtaQuaternion( IhtaEulerAngles( angles.x, angles.y, angles.z ) ), glm::quat( angles ) );
	const auto recovered = rotation.GetAxisAndAngle( );
	CheckVector( recovered.m_v3Axis, glm::axis( expected ) );
	CheckScalar( recovered.m_fAngle, glm::angle( expected ) );
	const glm::vec3 euler = glm::eulerAngles( expected );
	const auto actual = rotation.GetAngles( );
	CheckScalar( actual.a, euler.x ); CheckScalar( actual.b, euler.y ); CheckScalar( actual.c, euler.z );
	float roll, pitch, yaw;
	rotation.GetAngles( roll, pitch, yaw );
	CheckScalar( roll, euler.x ); CheckScalar( pitch, euler.y ); CheckScalar( yaw, euler.z );

	const glm::vec3 from( 2, -1, 3 );
	for( const glm::vec3 to : { glm::vec3( -4, 2, 7 ), -from, from * 3.0f } )
		CheckQuaternion( IhtaQuaternion( IhtaVector( from ), IhtaVector( to ) ), glm::quat( glm::normalize( from ), glm::normalize( to ) ) );
	CheckQuaternion( IhtaQuaternion( IhtaVector( ), IhtaVector( from ) ), glm::quat( 1, 0, 0, 0 ) );
	CheckQuaternion( IhtaQuaternion( IhtaVector( from ), IhtaVector( ) ), glm::quat( 1, 0, 0, 0 ) );
	const auto neutralAxis = IhtaQuaternion( ).GetAxisAndAngle( );
	CheckVector( neutralAxis.m_v3Axis, glm::vec3( 0, 0, 1 ) );
	REQUIRE( neutralAxis.m_fAngle == 0 );
}

TEST_CASE( "Quaternion arithmetic preserves GLM operand order", "[IHTA3DMath][quaternion][glm]" )
{
	const glm::quat a( 4, 1, -2, 3 ), b( -1, 5, 2, -3 );
	const IhtaQuaternion lhs( a ), rhs( b );
	CheckQuaternion( lhs + rhs, a + b );
	CheckQuaternion( lhs - rhs, a - b );
	CheckQuaternion( lhs * rhs, a * b );
	CheckQuaternion( rhs * lhs, b * a );
	CheckQuaternion( lhs * 2.5f, a * 2.5f );
	CheckQuaternion( 2.5f * lhs, 2.5f * a );
	CheckQuaternion( lhs / 2.5f, a / 2.5f );
	auto value = lhs;
	REQUIRE( &( value += rhs ) == &value ); CheckQuaternion( value, a + b );
	value = lhs;
	REQUIRE( &( value -= rhs ) == &value ); CheckQuaternion( value, a - b );
	value = lhs;
	REQUIRE( &( value *= rhs ) == &value ); CheckQuaternion( value, a * b );
	value = lhs;
	REQUIRE( &( value *= 2.5f ) == &value ); CheckQuaternion( value, a * 2.5f );
	value = lhs;
	REQUIRE( &( value /= 2.5f ) == &value ); CheckQuaternion( value, a / 2.5f );
}

TEST_CASE( "Quaternion methods distinguish normalization inverse and conjugate", "[IHTA3DMath][quaternion][glm]" )
{
	// Nonunit input distinguishes inverse from conjugate and exposes missing normalization.
	const glm::quat a( 4, 1, -2, 3 ), b( -1, 5, 2, -3 );
	const IhtaQuaternion original( a );
	CheckScalar( original.GetLength( ), glm::length( a ) );
	CheckScalar( original.GetLengthSquared( ), glm::dot( a, a ) );
	CheckScalar( original.Dot( IhtaQuaternion( b ) ), glm::dot( a, b ) );
	CheckQuaternion( original.GetNormalized( ), glm::normalize( a ) );
	CheckQuaternion( original.Normalized( ), glm::normalize( a ) );
	CheckQuaternion( original.GetInverted( ), glm::inverse( a ) );
	CheckQuaternion( original.GetComplexConjugated( ), glm::conjugate( a ) );
	CheckQuaternion( -original, glm::inverse( a ) ); // Vista's unary-minus convention.
	CheckQuaternion( original, a );
	auto value = original;
	value.Normalize( ); CheckQuaternion( value, glm::normalize( a ) );
	value = original;
	value.Invert( ); CheckQuaternion( value, glm::inverse( a ) );
	value = original;
	value.ComplexConjugate( ); CheckQuaternion( value, glm::conjugate( a ) );
}

TEST_CASE( "Quaternion rotation and vector multiplication use different GLM operations", "[IHTA3DMath][quaternion][glm]" )
{
	const glm::quat unit = glm::normalize( glm::quat( 4, 1, -2, 3 ) );
	const glm::vec3 vector( 5, -6, 7 );
	const IhtaVector input( vector, 99 );
	CheckVector( IhtaQuaternion( unit ).Rotate( input ), unit * vector );
	const glm::quat nonunit = 2.0f * unit;
	const IhtaQuaternion rotation( nonunit );
	const glm::quat pure( 0.0f, vector );
	STATIC_REQUIRE( std::is_same_v<decltype( rotation * input ), IhtaQuaternion> );
	STATIC_REQUIRE( std::is_same_v<decltype( input * rotation ), IhtaQuaternion> );
	CheckQuaternion( rotation * input, nonunit * pure );
	CheckQuaternion( input * rotation, pure * nonunit );
	// Vista Rotate uses q*v*conjugate(q), even for nonunit q; the vector's w is ignored.
	const glm::quat rotated = nonunit * pure * glm::conjugate( nonunit );
	CheckVector( rotation.Rotate( input ), glm::vec3( rotated.x, rotated.y, rotated.z ) );
}

TEST_CASE( "Quaternion interpolation and camera helpers adapt GLM", "[IHTA3DMath][quaternion][glm]" )
{
	const glm::quat start = glm::normalize( glm::quat( 4, 1, -2, 3 ) );
	const glm::quat end = glm::normalize( glm::quat( -1, 5, 2, -3 ) );
	const IhtaQuaternion rotation( start );
	for( float fraction : { 0.0f, 0.23f, 1.0f } )
		CheckQuaternion( rotation.Slerp( IhtaQuaternion( end ), fraction ), glm::slerp( start, end, fraction ) );
	CheckVector( rotation.GetViewDir( ), start * glm::vec3( 0, 0, -1 ) );
	CheckVector( rotation.GetUpDir( ), start * glm::vec3( 0, 1, 0 ) );
	const glm::vec3 view = start * glm::vec3( 0, 0, -1 ), up = start * glm::vec3( 0, 1, 0 );
	IhtaQuaternion camera;
	camera.SetFromViewAndUpDir( IhtaVector( view ), IhtaVector( up ) );
	// quatLookAtRH expresses the intended camera convention independently of
	// the wrapper's manual basis assembly followed by quat_cast.
	CheckQuaternion( camera, glm::quatLookAtRH( view, up ) );
}

TEST_CASE( "Equality comparison and validity", "[IHTA3DMath][contract]" )
{
	const IhtaVector vector( 1, 2, 3, 4 );
	const IhtaQuaternion quaternion( 1, 2, 3, 4 );
	REQUIRE( vector == vector );
	REQUIRE( quaternion == quaternion );
	REQUIRE( quaternion.Compare( quaternion ) == 1 );
	REQUIRE( quaternion.Compare( IhtaQuaternion( -1, -2, -3, -4 ) ) == -1 );
	REQUIRE( quaternion.Compare( IhtaQuaternion( ) ) == 0 );
	REQUIRE( quaternion != IhtaQuaternion( -1, -2, -3, -4 ) );
	REQUIRE( vector.CheckForValidity( ) );
	REQUIRE( quaternion.CheckForValidity( ) );
	for( int i = 0; i < 4; ++i )
	{
		CAPTURE( i );
		auto changedVector = vector;
		auto changedQuaternion = quaternion;
		changedVector[i] = std::nextafter( vector[i], 10.0f );
		changedQuaternion[i] = std::nextafter( quaternion[i], 10.0f );
		REQUIRE_FALSE( changedVector == vector );
		REQUIRE( changedVector != vector );
		REQUIRE_FALSE( changedQuaternion == quaternion );
		REQUIRE( changedQuaternion != quaternion );
		for( float invalid : { std::numeric_limits<float>::infinity( ), std::numeric_limits<float>::quiet_NaN( ) } )
		{
			changedVector[i] = invalid;
			changedQuaternion[i] = invalid;
			REQUIRE_FALSE( changedVector.CheckForValidity( ) );
			REQUIRE_FALSE( changedQuaternion.CheckForValidity( ) );
		}
	}
}
