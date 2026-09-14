/**
 * \file quaternion.h
 * \brief Header for the Quaternion class.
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
struct IHTA3DMATH_EXPORT IhtaEulerAngles
{
	IhtaEulerAngles(float roll = 0.0f, float pitch = 0.0f, float yaw = 0.0f) : a(roll), b(pitch), c(yaw) {}
	template<class T, std::enable_if_t<std::is_same_v<T, ::VistaEulerAngles>, int> = 0>
	IhtaEulerAngles(const T& angles) : a(angles.a), b(angles.b), c(angles.c) {}
	template<class T, std::enable_if_t<std::is_same_v<T, ::VistaEulerAngles>, int> = 0>
	operator T() const { return T(a, b, c); }
	float a, b, c;
};

/** Normalized rotation axis and angle in radians, using ViSTA's member names. */
class IHTA3DMATH_EXPORT IhtaAxisAndAngle
{
public:
	IhtaAxisAndAngle() : m_v3Axis(0.0f, 0.0f, 1.0f), m_fAngle(0.0f) {}
	explicit IhtaAxisAndAngle(const IhtaVector& axis, float angle) : m_v3Axis(axis), m_fAngle(angle) { m_v3Axis.Normalize(); }
	template<class T, std::enable_if_t<std::is_same_v<T, ::VistaAxisAndAngle>, int> = 0>
	IhtaAxisAndAngle(const T& rotation) : m_v3Axis(rotation.m_v3Axis), m_fAngle(rotation.m_fAngle) {}
	template<class T, std::enable_if_t<std::is_same_v<T, ::VistaAxisAndAngle>, int> = 0>
	operator T() const { return T(m_v3Axis, m_fAngle); }
	IhtaVector m_v3Axis;
	float m_fAngle;
};

/** GLM quaternion with ViSTA's x,y,z,w constructor, indexing and array order.
 * Use Rotate(vector) to rotate. Quaternion/vector multiplication is a Hamilton
 * product with the pure quaternion (x,y,z,0), as in VistaQuaternion.
 */
class IHTA3DMATH_EXPORT IhtaQuaternion
{
public:
	using value_type = float;

	IhtaQuaternion() : m_Data(1.0f, 0.0f, 0.0f, 0.0f) {}
	IhtaQuaternion(float x, float y, float z, float w) : m_Data(w, x, y, z) {}
	explicit IhtaQuaternion(const glm::quat& quaternion) : m_Data(quaternion) {}
	explicit IhtaQuaternion(const glm::mat3& rotation) : m_Data(glm::quat_cast(rotation)) {}
	explicit IhtaQuaternion(const glm::mat4& rotation) : m_Data(glm::quat_cast(rotation)) {}
	explicit IhtaQuaternion(const float values[4]) : IhtaQuaternion(values[0], values[1], values[2], values[3]) {}
	explicit IhtaQuaternion(const double values[4])
	    : IhtaQuaternion(static_cast<float>(values[0]), static_cast<float>(values[1]), static_cast<float>(values[2]), static_cast<float>(values[3])) {}
	IhtaQuaternion(const IhtaAxisAndAngle& rotation) : m_Data(glm::angleAxis(rotation.m_fAngle, rotation.m_v3Axis.GetGLMVector())) {}
	IhtaQuaternion(const IhtaEulerAngles& angles) : m_Data(glm::vec3(angles.a, angles.b, angles.c)) {}
	explicit IhtaQuaternion(const IhtaVector& from, const IhtaVector& to) : IhtaQuaternion()
	{
		// A zero direction has no rotation. GLM handles aligned/opposed nonzero
		// directions without a second implementation of the rotation algorithm.
		if (from.GetIsZeroVector() || to.GetIsZeroVector()) return;
		m_Data = glm::quat(glm::normalize(from.GetGLMVector()), glm::normalize(to.GetGLMVector()));
	}
	template<class T, std::enable_if_t<std::is_same_v<T, ::VistaQuaternion>, int> = 0>
	IhtaQuaternion(const T& quaternion) : IhtaQuaternion(quaternion[0], quaternion[1], quaternion[2], quaternion[3]) {}
	template<class T, std::enable_if_t<std::is_same_v<T, ::VistaQuaternion>, int> = 0>
	operator T() const { return T(m_Data.x, m_Data.y, m_Data.z, m_Data.w); }

	float& operator[](std::size_t index)
	{
		// Do not rely on GLM's configurable quaternion storage/index order.
		switch (index) {
		case 0: return m_Data.x; case 1: return m_Data.y;
		case 2: return m_Data.z; case 3: return m_Data.w;
		default: throw std::out_of_range("IhtaQuaternion index out of range");
		}
	}
	const float& operator[](std::size_t index) const
	{
		switch (index) {
		case 0: return m_Data.x; case 1: return m_Data.y;
		case 2: return m_Data.z; case 3: return m_Data.w;
		default: throw std::out_of_range("IhtaQuaternion index out of range");
		}
	}
	template<class T> void SetValues(const T values[4])
	{
		m_Data = glm::quat(static_cast<float>(values[3]), static_cast<float>(values[0]), static_cast<float>(values[1]), static_cast<float>(values[2]));
	}
	void SetValues(float x, float y, float z, float w) { m_Data = glm::quat(w, x, y, z); }
	template<class T> void GetValues(T values[4]) const
	{
		values[0] = static_cast<T>(m_Data.x); values[1] = static_cast<T>(m_Data.y);
		values[2] = static_cast<T>(m_Data.z); values[3] = static_cast<T>(m_Data.w);
	}

	float GetLength() const { return glm::length(m_Data); }
	float GetLengthSquared() const { return glm::dot(m_Data, m_Data); }
	float Dot(const IhtaQuaternion& other) const { return glm::dot(m_Data, other.m_Data); }
	void Normalize() { m_Data = glm::normalize(m_Data); }
	IhtaQuaternion GetNormalized() const { return IhtaQuaternion(glm::normalize(m_Data)); }
	IhtaQuaternion Normalized() const { return GetNormalized(); }
	void SetToNeutralQuaternion() { m_Data = glm::quat(1.0f, 0.0f, 0.0f, 0.0f); }
	// GLM's inverse also handles non-unit quaternions correctly.
	void Invert() { m_Data = glm::inverse(m_Data); }
	IhtaQuaternion GetInverted() const { return IhtaQuaternion(glm::inverse(m_Data)); }
	void ComplexConjugate() { m_Data = glm::conjugate(m_Data); }
	IhtaQuaternion GetComplexConjugated() const { return IhtaQuaternion(glm::conjugate(m_Data)); }
	bool CheckForValidity() const
	{
		const glm::vec4 components(m_Data.x, m_Data.y, m_Data.z, m_Data.w);
		return !glm::any(glm::isnan(components)) && !glm::any(glm::isinf(components));
	}
	IhtaAxisAndAngle GetAxisAndAngle() const
	{
		if (glm::length(glm::vec3(m_Data.x, m_Data.y, m_Data.z)) < std::numeric_limits<float>::epsilon()) return IhtaAxisAndAngle();
		return IhtaAxisAndAngle(IhtaVector(glm::axis(m_Data)), glm::angle(m_Data));
	}
	IhtaEulerAngles GetAngles() const
	{
		const glm::vec3 angles = glm::eulerAngles(m_Data);
		return IhtaEulerAngles(angles.x, angles.y, angles.z);
	}
	void GetAngles(float& roll, float& pitch, float& yaw) const
	{
		const IhtaEulerAngles angles = GetAngles(); roll = angles.a; pitch = angles.b; yaw = angles.c;
	}
	IhtaVector Rotate(const IhtaVector& vector) const
	{
		const glm::quat rotated = m_Data * glm::quat(0.0f, vector.GetGLMVector()) * glm::conjugate(m_Data);
		return IhtaVector(rotated.x, rotated.y, rotated.z);
	}
	IhtaQuaternion Slerp(const IhtaQuaternion& end, float fraction) const { return IhtaQuaternion(glm::slerp(m_Data, end.m_Data, fraction)); }
	int Compare(const IhtaQuaternion& other) const
	{
		if (*this == other) return 1;
		return glm::all(glm::equal(m_Data, -other.m_Data)) ? -1 : 0;
	}
	IhtaVector GetViewDir() const { return Rotate(IhtaVector(0.0f, 0.0f, -1.0f, 0.0f)); }
	IhtaVector GetUpDir() const { return Rotate(IhtaVector(0.0f, 1.0f, 0.0f, 0.0f)); }
	void SetFromViewAndUpDir(const IhtaVector& view, const IhtaVector& up)
	{
		const glm::vec3 z = -view.GetGLMVector();
		m_Data = glm::quat_cast(glm::mat3(glm::cross(up.GetGLMVector(), z), up.GetGLMVector(), z));
	}

	IhtaQuaternion operator+(const IhtaQuaternion& other) const { return IhtaQuaternion(m_Data + other.m_Data); }
	IhtaQuaternion operator-(const IhtaQuaternion& other) const { return IhtaQuaternion(m_Data - other.m_Data); }
	IhtaQuaternion operator*(const IhtaQuaternion& other) const { return IhtaQuaternion(m_Data * other.m_Data); }
	IhtaQuaternion operator*(const IhtaVector& vector) const { return IhtaQuaternion(m_Data * glm::quat(0.0f, vector.GetGLMVector())); }
	friend IhtaQuaternion operator*(const IhtaVector& vector, const IhtaQuaternion& quaternion)
	{
		return IhtaQuaternion(glm::quat(0.0f, vector.GetGLMVector()) * quaternion.m_Data);
	}
	IhtaQuaternion operator*(float scalar) const { return IhtaQuaternion(m_Data * scalar); }
	IhtaQuaternion operator/(float scalar) const { return IhtaQuaternion(m_Data / scalar); }
	friend IhtaQuaternion operator*(float scalar, const IhtaQuaternion& quaternion) { return quaternion * scalar; }
	IhtaQuaternion& operator+=(const IhtaQuaternion& other) { m_Data += other.m_Data; return *this; }
	IhtaQuaternion& operator-=(const IhtaQuaternion& other) { m_Data -= other.m_Data; return *this; }
	IhtaQuaternion& operator*=(const IhtaQuaternion& other) { m_Data *= other.m_Data; return *this; }
	IhtaQuaternion& operator*=(float scalar) { m_Data *= scalar; return *this; }
	IhtaQuaternion& operator/=(float scalar) { m_Data /= scalar; return *this; }
	// VistaQuaternion uses unary minus for the inverse rotation.
	IhtaQuaternion operator-() const { return GetInverted(); }
	bool operator==(const IhtaQuaternion& other) const { return glm::all(glm::equal(m_Data, other.m_Data)); }
	bool operator!=(const IhtaQuaternion& other) const { return !(*this == other); }
	glm::quat& GetGLMQuat() { return m_Data; }
	const glm::quat& GetGLMQuat() const { return m_Data; }
	operator glm::quat() const { return m_Data; }
	friend std::ostream& operator<<(std::ostream& stream, const IhtaQuaternion& quaternion)
	{
		return stream << "(" << quaternion[0] << ", " << quaternion[1] << ", " << quaternion[2] << " | " << quaternion[3] << ")";
	}

private:
	glm::quat m_Data;
};

using AxisAndAngle = IhtaAxisAndAngle;
using EulerAngles = IhtaEulerAngles;
using Quaternion = IhtaQuaternion;

} // namespace IHTA::N3DMath

using IhtaAxisAndAngle = IHTA::N3DMath::IhtaAxisAndAngle;
using IhtaEulerAngles = IHTA::N3DMath::IhtaEulerAngles;
using IhtaQuaternion = IHTA::N3DMath::IhtaQuaternion;

#endif
