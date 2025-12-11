#ifndef OPENGL_3DRENDER_H_
#define OPENGL_3DRENDER_H_

#include "base_opengl_renderer.h"
#include "rendered_clouds.h"
#include "rendered_sphere.h"

class OpenGL3DRenderer : public BaseOpenGLRenderer
{
	Q_OBJECT

public:
	OpenGL3DRenderer(QObject* parent = nullptr);

	~OpenGL3DRenderer();

public:
	void set_clouds(std::vector<float> points, std::vector<float> colors);

	void add_clouds(std::vector<float> points, std::vector<float> colors);

	void set_sphere(std::vector<float> vertexs, std::vector<float> normals);

	void add_sphere(std::vector<float> vertexs, std::vector<float> normals);

	void set_offset(QVector3D offset);

public:
	bool initialize(QOpenGLWidget* parent_widget, int width, int height);

	void destroy();

	void render();

	void resizeWindown(int width, int height);

	void set_camera_position(QVector3D position);

	void set_center_position(QVector3D position);

	void set_perspective(float angle, float aspect_ratio, float min_val, float max_val);

	void add_object(QSharedPointer<BaseRenderedObject> rendered_object);

	void remove_object(int index);

	void set_render(bool is_render);

public:
	void rotate_start_position(float x, float y);

	void rotate_position(float x, float y);

	void translate_start_position(float x, float y);

	void translate_position(float x, float y);

	void zoom_in();

	void zoom_out();

private:
	bool												m_is_initialized;

	int													m_width;
	int													m_height;

	float												m_angle;
	float												m_min_val;
	float												m_max_val;
	float												m_aspect_ratio;

	float												m_rotate_control_start_x;
	float												m_rotate_control_start_y;
	float												m_translate_control_start_x;
	float												m_translate_control_start_y;

	QVector3D											m_camera_position;
	QVector3D											m_center_position;
	QVector3D											m_offset;

	QMatrix4x4											m_model_matrix;

	std::vector<QSharedPointer<BaseRenderedObject>>		m_rendered_objects;

	QOpenGLWidget*										m_parent_widget;
};



#endif;