#include "widget_opengl.h"


WidgetOpenGL::WidgetOpenGL(QWidget* parent)
{
    auto renderer = QSharedPointer<RendererOpenGL>::create();
    set_renderer(renderer);

    m_rendered_clouds = QSharedPointer<RenderedRandLaNetClouds>::create();
    m_rendered_sphere = QSharedPointer<RenderedSphere>::create();

    m_renderer->add_object(m_rendered_clouds);
    m_renderer->add_object(m_rendered_sphere);

}


WidgetOpenGL::~WidgetOpenGL()
{
    makeCurrent();
    m_renderer->destroy();
    doneCurrent();
}


void WidgetOpenGL::set_clouds(std::vector<float> _points, std::vector<float> _colors)
{
    qDebug() <<"widget opengl set_clouds";
    
    makeCurrent();
    dynamic_cast<RendererOpenGL*>(m_renderer.data())->set_clouds(_points, _colors);
    doneCurrent();
    update();
}


void WidgetOpenGL::set_spheres(std::vector<float> _points, std::vector<float> _colors)
{
    qDebug() <<"widget opengl set_spheres";

    makeCurrent();
    dynamic_cast<RendererOpenGL*>(m_renderer.data())->set_spheres(_points, _colors);
    doneCurrent();
    update();
}


void WidgetOpenGL::add_spheres(std::vector<float> _points, std::vector<float> _colors)
{
    qDebug() <<"widget opengl add_spheres";

}


void WidgetOpenGL::set_offsets(std::vector<QVector3D> offsets)
{
    qDebug() <<"widget opengl set_offsets";

    makeCurrent();
    dynamic_cast<RendererOpenGL*>(m_renderer.data())->set_offsets(offsets);
	doneCurrent();
	update();

}



void WidgetOpenGL::set_parent(QWidget* parent)
{
    m_parent_widget = parent;
}


void WidgetOpenGL::set_renderer(QSharedPointer<BaseOpenGLRenderer> _renderer)
{
    m_renderer = _renderer;
}


void WidgetOpenGL::initializeGL()
{
    qDebug() << "initializeGL called";
    if(m_renderer->initialize(this, 1000, 800))
    {
        m_renderer->set_render(true);
    }
}


void WidgetOpenGL::resizeGL(int w, int h)
{
    m_renderer->resizeWindow(w, h);
}


void WidgetOpenGL::paintGL()
{
    m_renderer->render();
}


void WidgetOpenGL::mousePressEvent(QMouseEvent* _event)
{
    qDebug() << "mousePressEvent";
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
        m_right_button = true;
        m_renderer->translate_start_position(_event->x(), _event->y());
        break;
    }
    default:
        break;
    }
}


void WidgetOpenGL::mouseMoveEvent(QMouseEvent* _event)
{
    qDebug() << "mouseMoveEvent";
    if (_event->buttons() & Qt::LeftButton)
    {
        if (m_left_button)
        {
            m_renderer->rotate_position(_event->x(), _event->y());
            update();
            return;
        }
    }

    if (_event->buttons() & Qt::RightButton)
    {
        if (m_right_button)
        {
            m_renderer->translate_position(_event->x(), _event->y());
            update();
            return;
        }
    }
}


void WidgetOpenGL::mouseReleaseEvent(QMouseEvent* _event)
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


void WidgetOpenGL::wheelEvent(QWheelEvent* _event)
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


