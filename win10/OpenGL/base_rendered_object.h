#ifndef BASE_RENDERED_OBJECT
#define BASE_RENDERED_OBJECT

#include <QtWidgets/QOpenGLWidget>
#include <QString>
#include <QVector3D>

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
	BaseRenderedObject(QObject* parent = nullptr) {};

	virtual ~BaseRenderedObject() {};

public:
	virtual bool initialize(QOpenGLWidget* parent_widget)											= 0;

	virtual void destroy()																			= 0;

	virtual void render(QMatrix4x4 _mvpx, QMatrix4x4 model_matrix)									= 0;

	virtual void set_render(bool is_render)															= 0;

	virtual void set_uniform(QString , float)														= 0;

	virtual void set_uniform_vec3(QString , QVector3D)												= 0;
};



#endif;
