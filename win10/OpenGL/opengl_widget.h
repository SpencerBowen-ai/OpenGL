#ifndef OPENGL_WIDGET_H_
#define OPENGL_WIDGET_H_

#include "opengl_3Drenderer.h"

#include <QOpenGLWidget>
#include <QWheelEvent>
#include <QShowEvent>
#include <pcl/point_cloud.h>
#include <pcl/point_types.h>


class OpenGLWidget : public QOpenGLWidget
{
	Q_OBJECT

public:
	OpenGLWidget(QWidget* parent);

	~OpenGLWidget();

	void setParent(QWidget* parent);

	/**
	 * @brief		: 设置渲染器
	 * @param in	: none
	 * @return		: none
	*/
	void setRenderer(QSharedPointer<BaseOpenGLRenderer> renderer);

public slots:
	void set_clouds(std::vector<float> points, std::vector<float> colors);

	void set_sphere(std::vector<float> vertexs, std::vector<float> normals);

	void set_offset(pcl::PointXYZRGB point);

protected:
	/**
	 * @brief		: 初始化
	 * @param in	: none
	 * @return		none
	*/
	void initializeGL();

	/**
	 * @brief		:
	 * @param in	:
	 * @return		:
	*/
	void resizeGL(int w, int h);

	/**
	 * @brief		: 渲染
	 * @param in	: none
	 * @return		: none
	*/
	void painGL();

	/**
	 * @brief		: 鼠标按压
	 * @param in	: QMouseEvent
	 * @return		: none
	*/
	void mousePressEvent(QMouseEvent* _event);

	/**
	 * @brief		: 鼠标移动
	 * @param in	: QMouseEvent
	 * @return		: none
	*/
	void mouseMoveEvent(QMouseEvent* _event);

	/**
	 * @brief		: 鼠标释放
	 * @param in	: QMouseEent
	 * @return		: none
	*/
	void mouseReleaseEvent(QMouseEvent* _event);

	/**
	 * @brief		: 滑轮滚动
	 * @param in	: QWheelEvent
	 * @return		: none
	*/
	void wheelEvent(QWheelEvent* _event);

private:
	bool								m_left_button;
	bool								m_right_button;

	std::vector<float>					m_vertexs;
	std::vector<float>					m_normals;

	QSharedPointer<BaseOpenGLRenderer>	m_renderer;
	QSharedPointer<BaseRenderedObject>	m_rendered_clouds;
	QSharedPointer<BaseRenderedObject>	m_rendered_sphere;

	QWidget*							m_parent_widget;
};



#endif;