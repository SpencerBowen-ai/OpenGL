#ifndef RENDERED_CLOUDS_H_
#define RENDERED_CLOUDS_H_

#include "base_rendered_object.h"

class RenderedClouds : public BaseRenderedObject
{
	Q_OBJECT

public:
	RenderedClouds(QObject* parent = nullptr);

	~RenderedClouds();

public:
	void set_clouds(std::vector<float> _points, std::vector<float> _colors);

	void add_clouds(std::vector<float> _points, std::vector<float> _colors);

public:
	bool initialize(QOpenGLWidget* parent_widget);

	void destroy();

	void render(QMatrix4x4 _mvp, QMatrix4x4 model_matrix);

	void set_render(bool is_render);

	void set_uniform(QString _name, float _fval);

	void set_uniform_vec3(QString _name, QVector3D _vec3);

private:
	bool									m_is_initialized;
	bool									m_is_rendered;

	int										m_number_of_points;

	std::vector<float>						m_points;
	std::vector<float>						m_colors;

	//QMatrix4x4								m_mvp;
	QMatrix4x4								m_model_matrix;

	QSharedPointer<QOpenGLShaderProgram>	m_shader;
	QSharedPointer<QOpenGLBuffer>			m_vertex_buffer;
	QSharedPointer<QOpenGLBuffer>			m_color_buffer;

	QOpenGLWidget*							m_parent_widget;
};


#endif;
