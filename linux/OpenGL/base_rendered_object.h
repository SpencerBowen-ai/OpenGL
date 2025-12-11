#ifndef BASE_RENDERED_OBJECT_
#define BASE_RENDERED_OBJECT_

#include <vector>

#include <QtWidgets/QOpenGLWidget>
#include <QString>
#include <QDir>
#include <QVector3D>
#include <QSharedPointer>

#include <QOpenGLContext>
#include <QOpenGLBuffer>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLTexture>


class BaseRenderedObject : public QObject
{
    Q_OBJECT
public:
    BaseRenderedObject(QObject *parent = nullptr) {};

    virtual ~BaseRenderedObject() {};

public:
    virtual bool initialize(QOpenGLWidget* parent_widget)       = 0;

    virtual void destroy()                                      = 0;

    virtual void render(QMatrix4x4 _mvp)                        = 0;

    virtual void set_render(bool )                              = 0;

    virtual void set_uniform(QString, float)                    = 0;

    virtual void set_uniform_vec3(QString, QVector3D)           = 0;
};


#endif
