#ifndef RENDERED_SPHERE_H_
#define RENDERED_SPHERE_H_

#include "base_rendered_object.h"





class RenderedSphere : public BaseRenderedObject
{
    Q_OBJECT
public:
    RenderedSphere(QObject* parent = nullptr);

    ~RenderedSphere();

public:
    void set_shpere(std::vector<float> _points, std::vector<float> _colors);

    void add_shpere(std::vector<float> _points, std::vector<float> _colors);

public:
    bool initialize(QOpenGLWidget* parent_widget) override;

    void destroy() override;

    // void render(QMatrix4x4 _mvp) override;

    void render(QMatrix4x4 _mvp)override;

    void set_render(bool is_render) override;

    void set_uniform(QString _name, float gvalue) override;

    void set_uniform_vec3(QString _name, QVector3D _vec3) override;

    void set_offset(QVector3D offset);

    void set_offsets(std::vector<QVector3D> offsets);


private:
    bool                                    m_is_initialized { false };
    bool                                    m_is_render { false };

    int                                     m_number_points { 0 };

    QVector3D								m_offset{0.0f, 0.0f, 0.0f}; 
    std::vector<QVector3D>                  m_multil_offset;

    std::vector<float>                      m_points;
    std::vector<float>                      m_colors;

    QMatrix4x4                              m_model_matrix;

    QSharedPointer<QOpenGLShaderProgram>    m_shader;
    QSharedPointer<QOpenGLBuffer>           m_vertex_buffer;
    QSharedPointer<QOpenGLBuffer>           m_color_buffer;

    QOpenGLWidget*                          m_parent_widget { nullptr };
};

#endif
