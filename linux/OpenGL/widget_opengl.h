#ifndef WIDGET_OPENGL_
#define WIDGET_OPENGL_


#include "renderer_opengl.h"


#include <QOpenGLWidget>
#include <QWheelEvent>
#include <QShowEvent>
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>


class WidgetOpenGL : public QOpenGLWidget
{
    Q_OBJECT

public:
    WidgetOpenGL(QWidget* parent);

    ~WidgetOpenGL();

public:
    void set_parent(QWidget* parent);

    void set_renderer(QSharedPointer<BaseOpenGLRenderer> _renderer);

public slots:
    void set_clouds(std::vector<float> _points, std::vector<float> _colors);

    void set_spheres(std::vector<float> _points, std::vector<float> _colors);

    void add_spheres(std::vector<float> _points, std::vector<float> _colors);

    void set_offsets(std::vector<QVector3D> offsets);

protected:
    void initializeGL();

    void resizeGL(int w, int h);

    void paintGL();

    void mousePressEvent(QMouseEvent* _event);

    void mouseMoveEvent(QMouseEvent* _event);

    void mouseReleaseEvent(QMouseEvent* _event);

    void wheelEvent(QWheelEvent* _event);

private:
    bool                                    m_left_button { false };
    bool                                    m_right_button { false };

    QSharedPointer<BaseOpenGLRenderer>      m_renderer;
    QSharedPointer<RenderedRandLaNetClouds> m_rendered_clouds;
    QSharedPointer<RenderedSphere>          m_rendered_sphere;

    QWidget*                                m_parent_widget {nullptr} ;
};

#endif
