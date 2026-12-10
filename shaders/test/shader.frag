#version 330 core

in vec2 v_screen_pos;
flat in vec3 v_sphere_center;
flat in float v_sphere_radius;

uniform vec3 u_camera_position;
uniform vec2 u_resolution;
uniform mat4 u_projection;
uniform mat3 u_rotation;
uniform vec3 u_light_direction;

out vec4 frag_color;

float hitSphereDistance(vec3 rayOrigin, vec3 rayDir, vec3 center, float radius) {
    vec3 offsetFromCenter = rayOrigin - center;
    float a = dot(rayDir, rayDir);
    float b = 2.0 * dot(offsetFromCenter, rayDir);
    float c = dot(offsetFromCenter, offsetFromCenter) - radius * radius;
    float discriminant = b * b - 4.0 * a * c;
    if (discriminant < 0.0) return -1.0;
    return (-b - sqrt(discriminant)) / (2.0 * a);
    
}

void main() {
    vec3 view_dir = normalize(vec3(
        v_screen_pos.x / u_projection[0][0],
        v_screen_pos.y / u_projection[1][1],
        -1.0
    ));
    vec3 ray_origin = u_camera_position;
    vec3 ray_dir = normalize(u_rotation * view_dir);

    float hit_distance = hitSphereDistance(ray_origin, ray_dir, v_sphere_center, v_sphere_radius);
    if (hit_distance < 0.0) discard;
    
    vec3 hit_pos = ray_origin + ray_dir * hit_distance;
    vec3 normal = normalize(hit_pos - v_sphere_center);

    vec3 view_pos = transpose(u_rotation) * (hit_pos - u_camera_position);
    vec4 clip_pos = u_projection * vec4(view_pos, 1.0);
    float ndc_depth = clip_pos.z / clip_pos.w;
    gl_FragDepth = ndc_depth * 0.5 + 0.5;
    
    
    frag_color = vec4(1, 0.5, 0.1, 1.0) * dot(normal, u_light_direction);
} 