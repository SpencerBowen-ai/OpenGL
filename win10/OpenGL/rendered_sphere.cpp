#include "rendered_sphere.h"

#include <QDir>


RenderedSphere::RenderedSphere() :
	m_is_initialized(false), m_is_render(false), m_parent_widget(nullptr)
{
	m_number_points = 0;
	m_offset = QVector3D(0.0f, 0.0f, 0.0f);
}

RenderedSphere::~RenderedSphere()
{
	destroy();
}

bool RenderedSphere::initialize(QOpenGLWidget* parent_widget)
{
	if (parent_widget == nullptr)
	{
		return false;
	}

	m_parent_widget = parent_widget;

	m_shader  = QSharedPointer<QOpenGLShaderProgram>(new QOpenGLShaderProgram());
	m_vertex_buffer = QSharedPointer<QOpenGLBuffer>(new QOpenGLBuffer(QOpenGLBuffer::Type::VertexBuffer));
	m_normal_buffer = QSharedPointer<QOpenGLBuffer>(new QOpenGLBuffer(QOpenGLBuffer::Type::VertexBuffer));

	QDir project_dir(QDir::currentPath());
	QString vert_frag_dir = QString();
	vert_frag_dir = project_dir.path();

	m_shader->addShaderFromSourceFile(QOpenGLShader::Vertex, vert_frag_dir + "/sphere.vert");
	m_shader->addShaderFromSourceFile(QOpenGLShader::Vertex, vert_frag_dir + "sphere.frag");

	if (m_shader->link())
	{
		return false;
	}

	m_vertex_buffer->create();
	m_normal_buffer->create();

	m_is_initialized = true;

	return true;
}

void RenderedSphere::destroy()
{
	if (!m_is_initialized)
	{
		return;
	}

	m_vertex_buffer->release();
	m_vertex_buffer->destroy();

	m_normal_buffer->release();
	m_normal_buffer->destroy();

	m_shader->release();

	m_vertexs.clear();
	m_vertexs.shrink_to_fit();
	m_normals.clear();
	m_normals.shrink_to_fit();

	m_number_points = 0;
	m_is_initialized = false;
	m_is_render = false;
}

void RenderedSphere::render(QMatrix4x4 _mvp, QMatrix4x4 model_matrix)
{
	if (!m_is_initialized || m_number_points <=0)
	{
		return;
	}

	QOpenGLFunctions* f = m_parent_widget->context()->functions();

	m_shader->bind();
	m_shader->setUniformValue(m_shader->uniformLocation("MVP"), _mvp);
	m_shader->setUniformValue(m_shader->uniformLocation("model_matrix"), model_matrix);
	set_uniform_vec3("offset", m_offset);

	m_vertex_buffer->bind();
	f->glEnableVertexAttribArray(0);
	f->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), 0);

	m_normal_buffer->bind();
	f->glEnableVertexAttribArray(1);
	f->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), 0);

	// »æÖÆÊý¾Ý
	f->glDrawArrays(GL_TRIANGLES, 0, m_number_points);

	m_shader->release();
}

void RenderedSphere::set_render(bool is_render)
{
	m_is_render = is_render;
}

void RenderedSphere::set_uniform(QString name, float gval)
{
	m_shader->setUniformValue(m_shader->uniformLocation(name), gval);
}

void RenderedSphere::set_uniform_vec3(QString name, QVector3D vec3)
{
	m_shader->setUniformValue(m_shader->uniformLocation(name), vec3);
}

void RenderedSphere::set_sphere(std::vector<float> vertexs, std::vector<float> normals)
{
	if (!m_is_initialized)
	{
		return;
	}

	if (vertexs.empty() || vertexs.size() != normals.size())
	{
		return;
	}

	if (vertexs.size() % 3 != 0)
	{
		return;
	}

	m_vertexs = vertexs;
	m_normals = normals;

	m_vertex_buffer->bind();
	m_vertex_buffer->allocate(m_vertexs.data(), m_vertexs.size() * sizeof(GLfloat));

	m_normal_buffer->bind();
	m_normal_buffer->allocate(m_normals.data(), m_normals.size() * sizeof(GLfloat));

	m_number_points = static_cast<int>(m_vertexs.size() / 3);
}

void RenderedSphere::set_offset(QVector3D offset)
{
	m_offset = offset;
}

