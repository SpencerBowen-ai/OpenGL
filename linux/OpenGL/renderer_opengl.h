# ifndef RENDERER_OPENGL_
#define RENDERER_OPENGL_


#include "base_opengl_renderer.h"
#include "rendered_randla_clouds.h"
#include "rendered_sphere.h"


class RendererOpenGL : public BaseOpenGLRenderer
{
    Q_OBJECT

public:
    RendererOpenGL(QObject* parent = nullptr);

    ~RendererOpenGL();


public:
    void set_clouds(std::vector<float> _points, std::vector<float> _colors);

    void add_clouds(std::vector<float> _points, std::vector<float> _colors);

    void set_spheres(std::vector<float> _points, std::vector<float> _colors);

    void set_offset(QVector3D offset);

    void set_offsets(std::vector<QVector3D> offsets);

public:
    bool initialize(QOpenGLWidget* parent_widget, int width, int height);

    void destroy();

    void render();

    void resizeWindow(int width, int height);

    void set_camera_position(QVector3D _position);

    void set_center_position(QVector3D _position);

    void set_perspective(float angle, float aspect_ratio, float min_val, float max_val);

    void add_object(QSharedPointer<BaseRenderedObject> _object);

    void remove_object(int index);

    void set_render(bool is_render);

public:
    void rotate_start_position(float x, float y);

    void rotate_position(float x, float y);

    void translate_start_position(float x, float y);

    void translate_position(float x, float y);

    void zoom_in();

    void zoom_out();

private:
    bool                                            m_is_initialized { false };

    int                                             m_width  { 0 };
    int                                             m_height { 0 };

    float                                           m_angle         { 0.0f };
    float                                           m_aspect_ratio  { 0.0f };
    float                                           m_min_val       { 0.0f };
    float                                           m_max_val       { 0.0f };

    float                                           m_rotate_control_start_x    { 0.0f };
    float                                           m_rotate_control_start_y    { 0.0f };
    float                                           m_translate_control_start_x { 0.0f };
    float                                           m_translate_control_start_y { 0.0f };

    QVector3D                                       m_camera_position;
    QVector3D                                       m_center_position;

    QMatrix4x4                                      m_model_matrix;

    std::vector<QSharedPointer<BaseRenderedObject>> m_objects;

    QOpenGLWidget*                                  m_parent_widget { nullptr };


};


#endif
