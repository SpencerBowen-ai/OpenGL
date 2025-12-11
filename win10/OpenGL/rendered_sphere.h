#ifndef RENDERED_SPHERE_H_
#define RENDERED_SPHERE_H_

#include "base_rendered_object.h"

class RenderedSphere : public BaseRenderedObject
{
	Q_OBJECT

public:
	RenderedSphere();

	~RenderedSphere();

public:
	void set_sphere(std::vector<float> vertexs, std::vector<float> normals);

	void add_sphere(std::vector<float> vertexs, std::vector<float> normals);

	void set_offset(QVector3D offset);

public:
	bool initialize(QOpenGLWidget* parent_widget);

	void destroy();

	void render(QMatrix4x4 _mvp, QMatrix4x4 model_matrix);

	void set_render(bool is_render);

	void set_uniform(QString name, float gval);

	void set_uniform_vec3(QString name, QVector3D vec3);

private:
	bool	m_is_initialized;
	bool	m_is_render;

	QSharedPointer<QOpenGLShaderProgram>	m_shader;
	QSharedPointer<QOpenGLBuffer>			m_vertex_buffer;
	QSharedPointer<QOpenGLBuffer>			m_normal_buffer;

	int m_number_points;
	QVector3D	m_offset;
	std::vector<float> m_vertexs;
	std::vector<float> m_normals;

	QOpenGLWidget*	m_parent_widget;
};


#endif;