#version 330 core

layout(location = 0) in vec3 a_pos;
layout(location = 1) in float a_radius;

uniform vec3 u_camera_position;
uniform mat3 u_rotation;
uniform mat4 u_projection;

out vec2 v_screen_pos;
flat out vec3 v_sphere_center;
flat out float v_sphere_radius;

void main() {
    vec3 view_center = transpose(u_rotation) * (a_pos - u_camera_position);

    // Cull spheres completely behind the camera
    if (view_center.z > a_radius) {
        gl_Position = vec4(2.0, 2.0, 2.0, 1.0);
        return;
    }

    vec2 quad_corner = vec2(
        (gl_VertexID & 1) * 2.0 - 1.0,
        ((gl_VertexID >> 1) & 1) * 2.0 - 1.0
    );

    vec2 clip_pos;
    float z = -view_center.z;

    // Camera is inside or intersecting the near side of the sphere -> cover screen
    if (z <= a_radius + 0.1) {
        clip_pos = quad_corner;
    } else {
        float denom = sqrt(max(z * z - a_radius * a_radius, 0.0001));
        float half_h = (a_radius * u_projection[1][1]) / denom;
        float half_w = (a_radius * u_projection[0][0]) / denom;

        vec4 center_clip = u_projection * vec4(view_center, 1.0);
        vec2 center_ndc = center_clip.xy / center_clip.w;

        vec2 min_ndc = clamp(center_ndc - vec2(half_w, half_h), -1.0, 1.0);
        vec2 max_ndc = clamp(center_ndc + vec2(half_w, half_h), -1.0, 1.0);

        vec2 t = quad_corner * 0.5 + 0.5;
        clip_pos = mix(min_ndc, max_ndc, t);
    }

    v_screen_pos    = clip_pos;
    v_sphere_center = a_pos;
    v_sphere_radius = a_radius;

    gl_Position = vec4(clip_pos, 0.0, 1.0);
}