#ifndef BASE_OPENGL_RENDERER_
#define BASE_OPENGL_RENDERER_

#include "base_rendered_object.h"

class BaseOpenGLRenderer : public QObject
{
    Q_OBJECT

public:
    BaseOpenGLRenderer(QObject* parent = nullptr) {};

    ~BaseOpenGLRenderer() {};

public:
    virtual bool initialize(QOpenGLWidget* , int , int )   = 0;

    virtual void destroy() = 0;

    virtual void render() = 0;

    virtual void resizeWindow(int, int) = 0;

    virtual void set_camera_position(QVector3D ) = 0;

    virtual void set_center_position(QVector3D ) = 0;

    virtual void set_perspective(float, float, float, float ) = 0;

    virtual void add_object(QSharedPointer<BaseRenderedObject> ) = 0;

    virtual void remove_object(int ) = 0;

    virtual void set_render(bool) = 0;

public:
    virtual void rotate_start_position(float , float) = 0;

    virtual void rotate_position(float, float) = 0;

    virtual void translate_start_position(float, float) = 0;

    virtual void translate_position(float, float) = 0;

    virtual void zoom_in() = 0;

    virtual void zoom_out() = 0;
};



#endif
