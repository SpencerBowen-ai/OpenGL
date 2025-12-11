#include "rendered_clouds.h"

#include <QDir>


RenderedClouds::RenderedClouds(QObject *parent) :
	m_is_initialized(false), m_is_rendered(false), m_parent_widget(nullptr)
{
	m_model_matrix.setToIdentity();
}

RenderedClouds::~RenderedClouds()
{
	destroy();
}

bool RenderedClouds::initialize(QOpenGLWidget* parent_widget)
{
	if (parent_widget == nullptr)
	{
		return false;
	}

	m_parent_widget = parent_widget;

	m_vertex_buffer = QSharedPointer<QOpenGLBuffer>(new QOpenGLBuffer(QOpenGLBuffer::Type::VertexBuffer));
	m_color_buffer	= QSharedPointer<QOpenGLBuffer>(new QOpenGLBuffer(QOpenGLBuffer::Type::VertexBuffer));

	m_shader = QSharedPointer<QOpenGLShaderProgram>(new QOpenGLShaderProgram());

	QDir project_dir(QDir::currentPath());
	QString vert_frag_dir = QString();
	vert_frag_dir = project_dir.path();

	m_shader->addShaderFromSourceFile(QOpenGLShader::Vertex, vert_frag_dir + "clouds_shader.vert");
	m_shader->addShaderFromSourceFile(QOpenGLShader::Fragment, vert_frag_dir + "clouds_shader.frag");

	if (!m_shader->link())
	{
		return false;
	}

	m_vertex_buffer->create();
	m_color_buffer->create();

	m_is_initialized = true;

	return true;
}

void RenderedClouds::destroy()
{
	if (!m_is_initialized)
	{
		return;
	}

	m_vertex_buffer->destroy();
	m_vertex_buffer->release();

	m_color_buffer->destroy();
	m_color_buffer->release();

	m_shader->release();

	m_is_initialized = false;
}

void RenderedClouds::render(QMatrix4x4 _mvp, QMatrix4x4 model_matrix)
{
	if (!m_is_initialized || m_number_of_points <= 0)
	{
		return;
	}

	QOpenGLFunctions* f = m_parent_widget->context()->functions();

	QMatrix4x4 mvp;
	mvp = _mvp * m_model_matrix;

	m_shader->bind();
	m_shader->setUniformValue(m_shader->uniformLocation("MVP"), mvp);

	// 绑定顶点缓冲区并启用顶点属性数组
	m_vertex_buffer->bind();
	f->glEnableVertexAttribArray(0);
	f->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), 0);

	m_color_buffer->bind();
	f->glEnableVertexAttribArray(1);
	f->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), 0);

	// 绘制数据
	// 使用GL_POINTS绘制模式,从第一个点开始，绘制m_number_of_points个点
	f->glDrawArrays(GL_POINTS, 0, m_number_of_points);

	// 释放着色器程序
	m_shader->release();
}

void RenderedClouds::set_render(bool is_render)
{
	m_is_rendered = is_render;
}

void RenderedClouds::set_uniform(QString _name, float _fval)
{
	if (!m_is_initialized)
	{
		return;
	}

	m_shader->setUniformValue(m_shader->uniformLocation(_name), _fval);
}

void RenderedClouds::set_uniform_vec3(QString _name, QVector3D _vec3)
{
	if (!m_is_initialized)
	{
		return;
	}

	m_shader->setUniformValue(m_shader->uniformLocation(_name), _vec3);
}

void RenderedClouds::set_clouds(std::vector<float> _points, std::vector<float> _colors)
{
	if (!m_is_initialized)
	{
		return;
	}

	if (_points.empty() || _points.size() != _colors.size())
	{
		return;
	}

	if (_points.size() % 3 != 0)
	{
		return;
	}

	m_points = _points;
	m_colors = _colors;

	m_vertex_buffer->bind();
	m_vertex_buffer->allocate(m_points.data(), m_points.size() * sizeof(GLfloat));

	m_color_buffer->bind();
	m_color_buffer->allocate(m_colors.data(), m_colors.size() * sizeof(GLfloat));

	m_number_of_points = static_cast<int>(m_points.size() / 3);
}

void RenderedClouds::add_clouds(std::vector<float> _points, std::vector<float> _colors)
{
	if (!m_is_initialized)
	{
		return;
	}

	if (_points.empty() || _points.size() != _colors.size())
	{
		return;
	}

	if (_points.size() % 3 != 0)
	{
		return;
	}

	m_points.insert(m_points.end(), _points.begin(), _points.end());
	m_colors.insert(m_colors.end(), _colors.begin(), _colors.end());
}


