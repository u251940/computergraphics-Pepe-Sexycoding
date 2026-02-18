#include "camera.h"

#include "main/includes.h"
#include <iostream>

Camera::Camera()
{
	view_matrix.SetIdentity();
	SetOrthographic(-1,1,1,-1,-1,1);
}

Vector3 Camera::GetLocalVector(const Vector3& v)
{
	Matrix44 iV = view_matrix;
	if (iV.Inverse() == false)
		std::cout << "Matrix Inverse error" << std::endl;
	Vector3 result = iV.RotateVector(v);
	return result;
}

Vector3 Camera::ProjectVector(Vector3 pos)
{
    Vector4 pos4 = Vector4(pos.x, pos.y, pos.z, 1.0);
    Vector4 result = viewprojection_matrix * pos4;
    if (type == ORTHOGRAPHIC)
        return result.GetVector3();
    else
        return result.GetVector3() / result.w;
}

void Camera::Rotate(float angle, const Vector3& axis)
{
    Matrix44 R;
    R.MakeRotationMatrix(angle, axis);
    Vector3 new_front = R * (center - eye);
    center = eye + new_front;
    UpdateViewMatrix();
}

void Camera::Move(Vector3 delta)
{
	Vector3 localDelta = GetLocalVector(delta);
	eye = eye - localDelta;
	center = center - localDelta;
	UpdateViewMatrix();
}

void Camera::SetOrthographic(float left, float right, float top, float bottom, float near_plane, float far_plane)
{
	type = ORTHOGRAPHIC;

	this->left = left;
	this->right = right;
	this->top = top;
	this->bottom = bottom;
	this->near_plane = near_plane;
	this->far_plane = far_plane;

	UpdateProjectionMatrix();
}

void Camera::SetPerspective(float fov, float aspect, float near_plane, float far_plane)
{
	type = PERSPECTIVE;

	this->fov = fov;
	this->aspect = aspect;
	this->near_plane = near_plane;
	this->far_plane = far_plane;

	UpdateProjectionMatrix();
}

void Camera::LookAt(const Vector3& eye, const Vector3& center, const Vector3& up)
{
	this->eye = eye;
	this->center = center;
	this->up = up;

	UpdateViewMatrix();
}

void Camera::UpdateViewMatrix()
{
	// Reset Matrix (Identity)
	view_matrix.SetIdentity();

	// Comment this line to create your own projection matrix!
	//SetExampleViewMatrix();

	//Building Forward Vector
	Vector3 Forward = Vector3();
	Forward.Set(center.x - eye.x, center.y - eye.y, center.z - eye.z);
	Forward.Normalize();
	
	//Building Right Vector
	Vector3 Right = Forward.Cross(up).Normalize();

	//Building Top Vector
	Vector3 Top = Right.Cross(Forward).Normalize();
	
	Matrix44 rotationMatrix = Matrix44();
	rotationMatrix.Set(
		Right.x, Right.y, Right.z, 0,
		Top.x, Top.y, Top.z, 0,
		-Forward.x, -Forward.y, -Forward.z, 0,
		0, 0, 0, 1
	);

	//Making translation matrix
	Matrix44 Translation = Matrix44();
	Translation.SetIdentity();
	Translation.MakeTranslationMatrix(-eye.x, -eye.y, -eye.z);

	this->view_matrix = rotationMatrix * Translation;
	UpdateViewProjectionMatrix();
}


// Create a projection matrix
void Camera::UpdateProjectionMatrix()
{
	// Reset Matrix (Identity)
	projection_matrix.SetIdentity();

	// Comment this line to create your own projection matrix!
	//xampleProjectionMatrix();


	if (type == PERSPECTIVE) {
		float f = 1.0f / tanf((fov * DEG2RAD) * 0.5f);
		projection_matrix.Set(
			f / aspect, 0, 0, 0,
			0, f, 0, 0,
			0, 0, (far_plane + near_plane) / (near_plane - far_plane), (2 * far_plane * near_plane) / (near_plane - far_plane),
			0, 0, -1, 0
		);
	
	}
	else if (type == ORTHOGRAPHIC) {
		//Creating Orthographic matrix 
		projection_matrix.Set(
			2.0f / (right - left), 0, 0, -((right + left) / (right - left)),
			0, 2.0f / (top - bottom), 0, -(top + bottom) / (top - bottom),
			0, 0, -(2.0f) / (far_plane - near_plane), -(far_plane + near_plane) / (far_plane - near_plane),
			0, 0, 0, 1.0f);
	}

	UpdateViewProjectionMatrix();
}

void Camera::UpdateViewProjectionMatrix()
{
	viewprojection_matrix = projection_matrix * view_matrix;
}

Matrix44 Camera::GetViewProjectionMatrix()
{
	UpdateViewMatrix();
	UpdateProjectionMatrix();

	return viewprojection_matrix;
}

// The following methods have been created for testing.
// Do not modify them.

void Camera::SetExampleViewMatrix()
{
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	gluLookAt(eye.x, eye.y, eye.z, center.x, center.y, center.z, up.x, up.y, up.z);
	glGetFloatv(GL_MODELVIEW_MATRIX, view_matrix.m );
}

void Camera::SetExampleProjectionMatrix()
{
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	if (type == PERSPECTIVE)
		gluPerspective(fov, aspect, near_plane, far_plane);
	else
		glOrtho(left,right,bottom,top,near_plane,far_plane);

	glGetFloatv(GL_PROJECTION_MATRIX, projection_matrix.m );
	glMatrixMode(GL_MODELVIEW);
}
