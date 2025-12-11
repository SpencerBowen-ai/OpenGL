#ifndef BASE_OPENGL_RENDERER
#define BASE_OPENGL_RENDERER

#include "base_rendered_object.h"

class BaseOpenGLRenderer : public QObject
{
	Q_OBJECT

public:
	BaseOpenGLRenderer() {};

	virtual ~BaseOpenGLRenderer() {};

public:
	virtual bool initialize(QOpenGLWidget* parent_widget, int widrh, int height)				= 0;

	virtual void destroy()																		= 0;

	virtual void render()																		= 0;

	virtual void resizeWindown(int width, int height)											= 0;

	virtual void set_camera_position(QVector3D position)										= 0;

	virtual void set_center_position(QVector3D position)										= 0;

	virtual void set_perspective(float angle, float aspect_ratio, float min_val, float max_val) = 0;

	virtual void add_object(QSharedPointer<BaseRenderedObject> )								= 0;

	virtual void remove_object(int index)														= 0;

	virtual void set_render(bool is_render)														= 0;

	//virtual void set_offset(QVector3D offset)													= 0;

public:
	virtual void rotate_start_position(float x, float y)										= 0;

	virtual void rotate_position(float x, float y)												= 0;

	virtual void translate_start_position(float x, float y)										= 0;

	virtual void translate_position(float x, float y)											= 0;

	virtual void zoom_in()																		= 0;

	virtual void zoom_out()																		= 0;
};


#endif;
