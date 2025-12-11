#include "renderer_opengl.h"

#include <QVector3D>


RendererOpenGL::RendererOpenGL(QObject *parent) : BaseOpenGLRenderer(parent)
{
    m_width = 1000;
    m_height = 800;

    m_angle = 60;
    m_min_val = 1e-3;
    m_max_val = 1000;

    m_camera_position = QVector3D(0.0f, 0.0f, -10);
    m_center_position = QVector3D(0.0f, 0.0f, 0.0f);

    m_model_matrix.setToIdentity();

    m_objects.clear();
}


RendererOpenGL::~RendererOpenGL()
{
    destroy();
}


bool RendererOpenGL::initialize(QOpenGLWidget* parent_widget, int width, int height)
{
    if(!parent_widget || m_objects.empty())
    {
        return false;
    }

    m_parent_widget = parent_widget;

    m_width  = width;
    m_height = height;
    m_aspect_ratio = static_cast<float>(m_width) / static_cast<float>(m_height);

    for(const auto& ptr : m_objects)
    {
        if(!ptr->initialize(m_parent_widget))
        {
            break;
        }
    }
    
    m_is_initialized = true;

    return true;
}


void RendererOpenGL::destroy()
{
    if(!m_is_initialized)
    {
        return;
    }

    for(const auto& object : m_objects)
    {
        object->destroy();
    }

    m_objects.clear();
    m_objects.shrink_to_fit();

    m_is_initialized = false;
}


void RendererOpenGL::render()
{
    if(!m_is_initialized || m_objects.empty())
    {
        return;
    }

    QOpenGLFunctions* f = m_parent_widget->context()->functions();

    QMatrix4x4 mvp;
    mvp.perspective(m_angle, m_aspect_ratio, m_min_val, m_max_val);
    mvp.lookAt(m_camera_position, m_center_position, QVector3D(0.0f, 1.0f, 0.0f));

    mvp = mvp * m_model_matrix;

    f->glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    f->glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    f->glEnable(GL_DEPTH_TEST);

    for(size_t i = 0; i < m_objects.size(); ++i)
    {
        m_objects[i].get()->render(mvp);
    }
}


void RendererOpenGL::resizeWindow(int width, int height)
{
    if (!m_is_initialized)
    {
        return;
    }

    m_width	 = width;
    m_height = height;

    m_aspect_ratio = static_cast<float>(m_width) / static_cast<float>(m_height);
}


void RendererOpenGL::set_camera_position(QVector3D _position)
{
    m_camera_position = _position;
}


void RendererOpenGL::set_center_position(QVector3D _position)
{
    m_center_position = _position;
}


void RendererOpenGL::set_perspective(float angle, float aspect_ratio, float min_val, float max_val)
{
    m_angle	        = angle;
    m_min_val       = min_val;
    m_max_val       = max_val;
    m_aspect_ratio  = aspect_ratio;
}


void RendererOpenGL::add_object(QSharedPointer<BaseRenderedObject> _object)
{
    if(_object)
    {
        m_objects.emplace_back(_object);
    }
}


void RendererOpenGL::remove_object(int index)
{
    if (m_objects.empty())
    {
        return;
    }

    if (index < 0 || index >= m_objects.size())
    {
        return;
    }

    m_objects.erase(m_objects.begin() + index);
}


void RendererOpenGL::set_render(bool is_render)
{
    if (!m_is_initialized || m_objects.empty())
    {
        return;
    }

    for (const auto& ptr : m_objects)
    {
        ptr->set_render(is_render);
    }
}


void RendererOpenGL::rotate_start_position(float x, float y)
{
    if (!m_is_initialized)
    {
        return;
    }

    m_rotate_control_start_x = x;
    m_rotate_control_start_y = y;
}


void RendererOpenGL::rotate_position(float x, float y)
{
    qDebug() << "rotate_position";
    if (!m_is_initialized)
    {
        return;
    }

    float delta_x = (x - m_rotate_control_start_x) / static_cast<float>(m_width);
    float delta_y = (m_rotate_control_start_y - y) / static_cast<float>(m_height);

    m_rotate_control_start_x = x;
    m_rotate_control_start_y = y;

    QMatrix4x4 rotate_matrix;
    {
        rotate_matrix.setToIdentity();
        rotate_matrix.translate(m_center_position);
        rotate_matrix.rotate(-100 * delta_x, QVector3D(0, 1, 0));
        rotate_matrix.rotate(-100 * delta_y, QVector3D(1, 0, 0));
        rotate_matrix.translate(-m_center_position);
    }

    m_model_matrix = m_model_matrix * rotate_matrix;
}


void RendererOpenGL::translate_start_position(float x, float y)
{
    if (!m_is_initialized)
    {
        return;
    }

    m_translate_control_start_x = x;
    m_translate_control_start_y = y;
}


void RendererOpenGL::translate_position(float x, float y)
{
    qDebug() << "translate_position";
    if (!m_is_initialized)
    {
        return;
    }

    float delta_x = (m_translate_control_start_x - x) / static_cast<float>(m_width);
    float delta_y = (m_translate_control_start_y - y) / static_cast<float>(m_height);

    float delta_x_m = m_center_position.x() - delta_x;
    float delta_y_m = m_center_position.y() - delta_y;

    QMatrix4x4 translate_matrix;
    translate_matrix.setToIdentity();

    translate_matrix.translate(QVector3D(-delta_x_m / 5.0f, -delta_y_m / 5.0f, 0.0f));

    m_model_matrix = translate_matrix * m_model_matrix;
}


void RendererOpenGL::zoom_in()
{
    m_camera_position.setZ(m_camera_position.z() + 5);
}


void RendererOpenGL::zoom_out()
{
    m_camera_position.setZ(m_camera_position.z() - 5);
}


void RendererOpenGL::set_clouds(std::vector<float> _points, std::vector<float> _colors)
{
    qDebug() <<"renderer set_clouds";
    if (!m_is_initialized || m_objects.empty())
    {
        return;
    }

    auto obj = dynamic_cast<RenderedRandLaNetClouds*>(m_objects[0].get());
    obj->set_clouds(_points, _colors);
}


void RendererOpenGL::add_clouds(std::vector<float> _points, std::vector<float> _colors)
{
    if (!m_is_initialized || m_objects.empty())
    {
        return;
    }

    auto obj = dynamic_cast<RenderedRandLaNetClouds*>(m_objects[0].get());
    obj->add_clouds(_points, _colors);
}


void RendererOpenGL::set_spheres(std::vector<float> _points, std::vector<float> _colors)
{
    qDebug() <<"renderer set_spheres";
    if (!m_is_initialized || m_objects.empty())
    {
        return;
    }
    qDebug() << "renderer 的小球成功调用";
    auto obj = dynamic_cast<RenderedSphere*>(m_objects[1].get());
    obj->set_shpere(_points, _colors);
}


void RendererOpenGL::set_offset(QVector3D offset)
{
    qDebug() <<"renderer set_offset";

    if (!m_is_initialized || m_objects.empty())
    {
        return;
    }

    auto obj = dynamic_cast<RenderedSphere*>(m_objects[1].get());
    obj->set_offset(offset);

}


void RendererOpenGL::set_offsets(std::vector<QVector3D> offsets)
{
    qDebug() <<"renderer set_offsets";

    if (!m_is_initialized || m_objects.empty())
    {
        return;
    }

    auto obj = dynamic_cast<RenderedSphere*>(m_objects[1].get());
    obj->set_offsets(offsets);
}


