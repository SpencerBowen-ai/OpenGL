#include "opengl_widget.h"


OpenGLWidget::OpenGLWidget(QWidget* parent) :
	m_parent_widget(nullptr), m_left_button(false), m_right_button(false)
{
	//m_renderer = QSharedPointer<BaseOpenGLRenderer>(new OpenGL3DRenderer());
	// TODO 后面将renderer做参数传入
	auto renderer = QSharedPointer<BaseOpenGLRenderer>(new OpenGL3DRenderer());
	setRenderer(renderer);
	
	m_rendered_clouds = QSharedPointer<BaseRenderedObject>(new RenderedClouds());
	m_rendered_sphere = QSharedPointer<BaseRenderedObject>(new RenderedSphere());

	m_renderer->add_object(m_rendered_clouds);
	m_renderer->add_object(m_rendered_sphere);

	m_vertexs.clear();
	m_normals.clear();
}

OpenGLWidget::~OpenGLWidget()
{
	makeCurrent();
	m_renderer->destroy();
	doneCurrent();

	m_normals.clear();
	m_normals.clear();
	m_normals.shrink_to_fit();
	m_normals.shrink_to_fit();
}

void OpenGLWidget::setParent(QWidget* parent)
{
	m_parent_widget = parent;
}

void OpenGLWidget::setRenderer(QSharedPointer<BaseOpenGLRenderer> renderer)
{
	m_renderer = renderer;
}

void OpenGLWidget::initializeGL()
{
	if (m_renderer->initialize(this, 1000, 800))
	{
		m_renderer->set_render(true);
	}
}

void OpenGLWidget::resizeGL(int w, int h)
{
	m_renderer->resizeWindown(w, h);
}

void OpenGLWidget::painGL()
{
	m_renderer->render();
}

void OpenGLWidget::mousePressEvent(QMouseEvent* _event)
{
	switch (_event->button())
	{
	case Qt::LeftButton:
	{
		m_left_button = true;
		m_renderer->rotate_start_position(_event->x(), _event->y());
		break;
	}
	case Qt::RightButton:
	{
		m_right_button = right;
		m_renderer->translate_start_position(_event->x(), _event->y());
		break;
	}
	default:
		break;
	}
}

void OpenGLWidget::mouseMoveEvent(QMouseEvent* _event)
{
	if (_event->buttons() & Qt::LeftButton)
	{
		if (m_left_button)
		{
			m_renderer->rotate_position(_event->x(), _event->y());
			update();
			return;
		}
	}

	if (_event->button() & Qt::RightButton)
	{
		if (m_right_button)
		{
			m_renderer->translate_position(_event->x(), _event->y());
			update();
			return;
		}
	}
}

void OpenGLWidget::mouseReleaseEvent(QMouseEvent* _event)
{
	switch (_event->button())
	{
	case Qt::LeftButton:
	{
		m_left_button = false;
		break;
	}
	case Qt::RightButton:
	{
		m_right_button = false;
		break;
	}
	default:
		break;
	}
}

void OpenGLWidget::wheelEvent(QWheelEvent* _event)
{
	auto delta = _event->delta();

	if (delta > 0)
	{
		m_renderer->zoom_in();
		update();
	}
	else
	{
		m_renderer->zoom_out();
		update();
	}
}

void OpenGLWidget::set_clouds(std::vector<float> points, std::vector<float> colors)
{
	makeCurrent();
	auto renderer = dynamic_cast<OpenGL3DRenderer*>(m_renderer.get());
	renderer->add_clouds(points, colors);
	doneCurrent();
	update();
}

void OpenGLWidget::set_sphere(std::vector<float> vertexs, std::vector<float> normals)
{
	m_vertexs = vertexs;
	m_normals = normals;

	//makeCurrent();
	//auto renderer = dynamic_cast<OpenGL3DRenderer*>(m_renderer.get());
	//renderer->set_sphere(vertexs, normals);
	//doneCurrent();
	//update();
}

void OpenGLWidget::set_offset(pcl::PointXYZRGB point)
{
	makeCurrent();
	auto renderer = dynamic_cast<OpenGL3DRenderer*>(m_renderer.get());
	renderer->set_offset(QVector3D(point.x, point.y, point.z));
	renderer->set_sphere(m_vertexs, m_normals);
}











