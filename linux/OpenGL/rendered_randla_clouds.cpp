#include "rendered_randla_clouds.h"


RenderedRandLaNetClouds::RenderedRandLaNetClouds(QObject* parent) : BaseRenderedObject(parent)
{
    m_model_matrix.setToIdentity();

    m_points.clear();
    m_colors.clear();
}

RenderedRandLaNetClouds::~RenderedRandLaNetClouds()
{
    destroy();
}

bool RenderedRandLaNetClouds::initialize(QOpenGLWidget* parent)
{
    if(!parent)
    {
        return false;
    }

    m_parent_widget = parent;

    m_shader = QSharedPointer<QOpenGLShaderProgram>(new QOpenGLShaderProgram());

    m_vertex_buffer = QSharedPointer<QOpenGLBuffer>(new QOpenGLBuffer(QOpenGLBuffer::Type::VertexBuffer));
    m_color_buffer = QSharedPointer<QOpenGLBuffer>(new QOpenGLBuffer(QOpenGLBuffer::Type::VertexBuffer));

    QString sourceDir = QString(__FILE__);
    sourceDir = sourceDir.left(sourceDir.lastIndexOf('/'));
//    qDebug() << "Current working directory:" << QDir::currentPath();

    m_shader->addShaderFromSourceFile(QOpenGLShader::Vertex, sourceDir + "/vert_frag/clouds.vert");
    m_shader->addShaderFromSourceFile(QOpenGLShader::Fragment, sourceDir + "/vert_frag/clouds.frag");

    if(!m_shader->link())
    {
        return false;
    }

    m_vertex_buffer->create();
    m_color_buffer->create();

    m_is_initialized = true;

    return true;
}

void RenderedRandLaNetClouds::destroy()
{
    if(!m_is_initialized)
    {
        return;
    }

    m_vertex_buffer->destroy();
    m_vertex_buffer->release();

    m_color_buffer->destroy();
    m_color_buffer->release();

    m_shader->release();

    m_points.clear();
    m_colors.clear();

    m_points.shrink_to_fit();
    m_colors.shrink_to_fit();

    m_is_initialized = false;
    m_is_render      = false;
}

void RenderedRandLaNetClouds::render(QMatrix4x4 _mvp)
{
    if(!m_is_initialized || m_number_points == 0)
    {
        return;
    }

    QOpenGLFunctions* f = m_parent_widget->context()->functions();

    QMatrix4x4 mvp;
    mvp = _mvp;

    m_shader->bind();
    m_shader->setUniformValue(m_shader->uniformLocation("MVP"), mvp);

    m_vertex_buffer->bind();
    f->glEnableVertexAttribArray(0);
    f->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), 0);

    m_color_buffer->bind();
    f->glEnableVertexAttribArray(1);
    f->glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), 0);

    // Draw
    f->glDrawArrays(GL_POINTS, 0, m_number_points);

    m_shader->release();
}

void RenderedRandLaNetClouds::set_render(bool is_render)
{
    m_is_render = is_render;
}

void RenderedRandLaNetClouds::set_uniform(QString _name, float gvalue)
{
    if(!m_is_initialized)
    {
        return;
    }

    m_shader->setUniformValue(m_shader->uniformLocation(_name), gvalue);
}

void RenderedRandLaNetClouds::set_uniform_vec3(QString _name, QVector3D _vec3)
{
    if(!m_is_initialized)
    {
        return;
    }

    m_shader->setUniformValue(m_shader->uniformLocation(_name), _vec3);
}

void RenderedRandLaNetClouds::set_clouds(std::vector<float> _points, std::vector<float> _colors)
{
    qDebug() <<"rendered set_clouds";
    if(!m_is_initialized)
    {
        return;
    }

    if(_points.empty() || _points.size() != _colors.size())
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

    m_number_points = static_cast<int>(m_points.size() / 3);
    
}

void RenderedRandLaNetClouds::add_clouds(std::vector<float> _points, std::vector<float> _colors)
{
    if(!m_is_initialized)
    {
        return;
    }

    if(_points.empty() || _points.size() != _colors.size())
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
