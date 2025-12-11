#include "opengl_3Drenderer.h"


OpenGL3DRenderer::OpenGL3DRenderer(QObject* parent) :
	m_is_initialized(false), m_parent_widget(nullptr)
{
	m_width = 1000;
	m_height = 800;

	m_angle = 60;
	m_min_val = 1e-3;
	m_max_val = 1000;

	m_camera_position = QVector3D(0.0f, 0.0f, -10);
	m_center_position = QVector3D(0.0f, 0.0f, 0.0f);

	m_offset = QVector3D(0.0f, 0.0f, 0.0f);

	m_model_matrix.setToIdentity();

	m_rendered_objects.clear();
}

OpenGL3DRenderer::~OpenGL3DRenderer()
{
	destroy();
}

bool OpenGL3DRenderer::initialize(QOpenGLWidget* parent_widget, int width, int height)
{
	if (parent_widget == nullptr)
	{
		return false;
	}

	if (m_rendered_objects.empty())
	{
		return false;
	}

	m_parent_widget = parent_widget;

	m_width = width;
	m_height = height;
	m_aspect_ratio = static_cast<float>(m_width) / static_cast<float>(m_height);

	for (const auto& ptr : m_rendered_objects)
	{
		if (ptr->initialize(m_parent_widget))
		{
			break;
		}
	}

	m_is_initialized = true;

	return true;
}

void OpenGL3DRenderer::destroy()
{
	if (!m_is_initialized)
	{
		return;
	}

	for (const auto& ptr : m_rendered_objects)
	{
		ptr->destroy();
	}
	m_rendered_objects.clear();
	m_rendered_objects.shrink_to_fit();

	m_is_initialized = false;
}

void OpenGL3DRenderer::render()
{
	if (!m_is_initialized || m_rendered_objects.empty())
	{
		return;
	}

	QOpenGLFunctions* f = m_parent_widget->context()->functions();

	QMatrix4x4 mvp;
	// 设置视图投影矩阵透视投影参数
	mvp.perspective(m_angle, m_aspect_ratio, m_min_val, m_max_val);
	// 设置视图投影矩阵，使相机从m_camera_position位置看向m_center_position，并设置上方向为(0.0f, 1.0f, 0.0f)
	mvp.lookAt(m_camera_position, m_center_position, QVector3D(0.0f, 1.0f, 0.0f));

	mvp = mvp * m_model_matrix;

	// 清除颜色缓冲区、深度缓冲区
	f->glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	// 设置清屏颜色为黑色，透明度为0
	f->glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	// 启用深度测试，已确保渲染时正确处理深度信息
	f->glEnable(GL_DEPTH_TEST);

	for (size_t i = 0; i < m_rendered_objects.size(); ++i)
	{
		m_rendered_objects[i].get()->render(mvp, m_model_matrix);
	}
}

void OpenGL3DRenderer::resizeWindown(int width, int height)
{
	if (!m_is_initialized)
	{
		return;
	}

	m_width	 = width;
	m_height = height;

	m_aspect_ratio = static_cast<float>(m_width) / static_cast<float>(m_height);
}

void OpenGL3DRenderer::set_camera_position(QVector3D position)
{
	m_camera_position = position;
}

void OpenGL3DRenderer::set_center_position(QVector3D position)
{
	m_center_position = position;
}

void OpenGL3DRenderer::set_perspective(float angle, float aspect_ratio, float min_val, float max_val)
{
	m_angle	  = angle;
	m_min_val = min_val;
	m_max_val = max_val;
	m_aspect_ratio = aspect_ratio;
}

void OpenGL3DRenderer::add_object(QSharedPointer<BaseRenderedObject> rendered_object)
{
	if (rendered_object)
	{
		m_rendered_objects.emplace_back(rendered_object);
	}
}

void OpenGL3DRenderer::remove_object(int index)
{
	if (m_rendered_objects.empty())
	{
		return;
	}

	if (index < 0 || index >= m_rendered_objects.size())
	{
		return;
	}

	m_rendered_objects.erase(m_rendered_objects.begin() + index);
}

void OpenGL3DRenderer::set_render(bool is_render)
{
	if (!m_is_initialized || m_rendered_objects.empty())
	{
		return;
	}

	for (const auto& ptr : m_rendered_objects)
	{
		ptr->set_render(is_render);
	}
}


void OpenGL3DRenderer::rotate_start_position(float x, float y)
{
	if (!m_is_initialized)
	{
		return;
	}

	m_rotate_control_start_x = x;
	m_rotate_control_start_y = y;
}

void OpenGL3DRenderer::rotate_position(float x, float y)
{
	if (!m_is_initialized)
	{
		return;
	}

	// 计算归一化偏移增量
	float delta_x = (x - m_rotate_control_start_x) / static_cast<float>(m_width);
	float delta_y = (m_rotate_control_start_y - y) / static_cast<float>(m_height);

	// 更新rotate坐标
	m_rotate_control_start_x = x;
	m_rotate_control_start_y = y;

	// 计算旋转矩阵
	QMatrix4x4 rotate_matrix;
	// 匿名作用域中初始化和修改
	{
		rotate_matrix.setToIdentity();
		rotate_matrix.translate(m_center_position);
		rotate_matrix.rotate(-100 * delta_x, QVector3D(0, 1, 0));
		rotate_matrix.rotate(-100 * delta_y, QVector3D(1, 0, 0));
		rotate_matrix.translate(-m_center_position);
	}

	m_model_matrix = m_model_matrix * rotate_matrix;
}

void OpenGL3DRenderer::translate_start_position(float x, float y)
{
	if (!m_is_initialized)
	{
		return;
	}

	m_translate_control_start_x = x;
	m_translate_control_start_y = y;
}


void OpenGL3DRenderer::translate_position(float x, float y)
{
	if (!m_is_initialized)
	{
		return;
	}

	float delta_x = (m_translate_control_start_x - x) / static_cast<float>(m_width);
	float delta_y = (m_translate_control_start_y - y) / static_cast<float>(m_height);

	// 计算相机新的位置
	float delta_x_m = m_camera_position.x() - delta_x;
	float delta_y_m = m_camera_position.y() - delta_y;

	// 计算平移矩阵
	QMatrix4x4 translate_matrix;
	translate_matrix.setToIdentity();

	// 将平移矩阵平移到新的相机位置，/10是灵敏度
	translate_matrix.translate(QVector3D(-delta_x_m / 10.0f, -delta_y_m / 10.0f, 0.0f));

	m_model_matrix = m_model_matrix * translate_matrix;
}

void OpenGL3DRenderer::zoom_in()
{
	// 将相机位子朝z轴移动
	m_camera_position.setZ(m_camera_position.z() + 5);
}

void OpenGL3DRenderer::zoom_out()
{
	m_camera_position.setZ(m_camera_position.z() - 5);
}

void OpenGL3DRenderer::set_clouds(std::vector<float> points, std::vector<float> colors)
{
	if (!m_is_initialized || m_rendered_objects.empty())
	{
		return;
	}

	auto obj = dynamic_cast<RenderedClouds*>(m_rendered_objects[0].get());
	obj->set_clouds(points, colors);
}

void OpenGL3DRenderer::add_clouds(std::vector<float> points, std::vector<float> colors)
{
	if (!m_is_initialized || m_rendered_objects.empty())
	{
		return;
	}

	auto obj = dynamic_cast<RenderedClouds*>(m_rendered_objects[0].get());
	obj->add_clouds(points, colors);
}

void OpenGL3DRenderer::set_sphere(std::vector<float> vertexs, std::vector<float> normals)
{
	if (!m_is_initialized || m_rendered_objects.empty())
	{
		return;
	}

	auto obj = dynamic_cast<RenderedSphere*>(m_rendered_objects[1].get());
	obj->set_sphere(vertexs, normals);
}

void OpenGL3DRenderer::add_sphere(std::vector<float> vertexs, std::vector<float> normals)
{
	if (!m_is_initialized || m_rendered_objects.empty())
	{
		return;
	}

	auto obj = dynamic_cast<RenderedSphere*>(m_rendered_objects[1].get());
	obj->set_sphere(vertexs, normals);
}

void OpenGL3DRenderer::set_offset(QVector3D offset)
{
	if (!m_is_initialized || m_rendered_objects.empty())
	{
		return;
	}

	auto obj = dynamic_cast<RenderedSphere*>(m_rendered_objects[1].get());
	obj->set_offset(offset);
}



