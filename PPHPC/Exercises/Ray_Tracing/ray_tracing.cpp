#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <algorithm>

struct Vec3 {
    double x, y, z;
    Vec3 operator+(const Vec3& b) const { return {x + b.x, y + b.y, z + b.z}; }
    Vec3 operator-(const Vec3& b) const { return {x - b.x, y - b.y, z - b.z}; }
    Vec3 operator*(double s) const { return {x * s, y * s, z * s}; }
    Vec3 operator*(const Vec3& b) const { return {x * b.x, y * b.y, z * b.z}; }
    double dot(const Vec3& b) const { return x * b.x + y * b.y + z * b.z; }
    Vec3 norm() const { double l = std::sqrt(dot(*this)); return {x / l, y / l, z / l}; }
};

struct Ray { Vec3 orig, dir; };

struct Sphere {
    Vec3 center;
    double radius;
    Vec3 color;
    double reflect; // 0.0 to 1.0
};

// Returns distance t to closest intersection (-1 if miss), and outputs hit info
double intersectScene(const Ray& ray, const std::vector<Sphere>& spheres, double groundY,
                      Vec3& hitPoint, Vec3& hitNormal, Vec3& hitColor, double& hitReflect) {
    double closestT = 1e9;

    // 1. Check ground plane (y = groundY)
    if (std::abs(ray.dir.y) > 1e-6) {
        double t = (groundY - ray.orig.y) / ray.dir.y;
        if (t > 0.001 && t < closestT) {
            closestT = t;
            hitPoint = ray.orig + ray.dir * t;
            hitNormal = {0, 1, 0};
            hitColor = {0.6, 0.6, 0.6};
            hitReflect = 0.25;
        }
    }

    // 2. Check all spheres
    for (const auto& s : spheres) {
        Vec3 oc = ray.orig - s.center;
        double b = oc.dot(ray.dir);
        double c = oc.dot(oc) - s.radius * s.radius;
        double disc = b * b - c; // Note: ray.dir is normalized, so a = 1
        if (disc > 0) {
            double t = -b - std::sqrt(disc);
            if (t > 0.001 && t < closestT) {
                closestT = t;
                hitPoint = ray.orig + ray.dir * t;
                hitNormal = (hitPoint - s.center).norm();
                hitColor = s.color;
                hitReflect = s.reflect;
            }
        }
    }
    return (closestT < 1e9) ? closestT : -1.0;
}

Vec3 traceRay(const Ray& ray, const std::vector<Sphere>& spheres, double groundY, int bounce) {
    Vec3 hitPoint, hitNormal, hitColor;
    double hitReflect = 0.0;

    // 1. Determine visible surface
    double t = intersectScene(ray, spheres, groundY, hitPoint, hitNormal, hitColor, hitReflect);
    if (t < 0) {
        return {0.5, 0.7, 1.0}; // Sky color
    }

    // 2. Lighting & Shadows
    Vec3 lightPos = {5.0, 10.0, 5.0};
    Vec3 toLight = (lightPos - hitPoint).norm();
    Vec3 dummyP, dummyN, dummyC;
    double dummyR;

    // Cast shadow ray toward light
    bool inShadow = intersectScene({hitPoint + hitNormal * 0.001, toLight},
                                   spheres, groundY, dummyP, dummyN, dummyC, dummyR) > 0;

    double brightness = 0.15; // Ambient light
    if (!inShadow) {
        brightness += std::max(0.0, hitNormal.dot(toLight)); // Diffuse light
    }
    Vec3 color = hitColor * brightness;

    // 3. Reflections (up to 3 bounces)
    if (bounce < 3 && hitReflect > 0.0) {
        Vec3 reflectDir = (ray.dir - hitNormal * (2.0 * ray.dir.dot(hitNormal))).norm();
        Vec3 reflectColor = traceRay({hitPoint + hitNormal * 0.001, reflectDir},
                                     spheres, groundY, bounce + 1);
        color = color * (1.0 - hitReflect) + reflectColor * hitReflect;
    }

    return color;
}

int main() {
    const int N = 600; // N x N image
    const double groundY = -1.0;
    std::vector<Sphere> spheres = {
        {{ 0.0,  0.0, -4.5}, 1.0, {0.9, 0.9, 0.9}, 0.8}, // Mirror sphere
        {{-1.8, -0.2, -4.0}, 0.8, {0.9, 0.2, 0.2}, 0.4}, // Red sphere
        {{ 1.8, -0.2, -4.0}, 0.8, {0.2, 0.8, 0.3}, 0.4}  // Green sphere
    };

    // Pre-allocate framebuffer (ready for parallelization)
    std::vector<Vec3> image(N * N);
    Vec3 camPos = {0.0, 0.5, 1.0};
    double offsets[4][2] = {{0.25, 0.25}, {0.75, 0.25}, {0.25, 0.75}, {0.75, 0.75}};

    // Parallelize this outer loop (e.g., #pragma omp parallel for schedule(dynamic))
    for (int y = 0; y < N; ++y) {
        for (int x = 0; x < N; ++x) {
            Vec3 pixel = {0, 0, 0};

            // 4 camera samples per pixel
            for (int s = 0; s < 4; ++s) {
                double u = ((x + offsets[s][0]) / N) * 2.0 - 1.0;
                double v = 1.0 - ((y + offsets[s][1]) / N) * 2.0;
                Vec3 dir = Vec3{u, v, -1.5}.norm();
                pixel = pixel + traceRay({camPos, dir}, spheres, groundY, 0);
            }

            image[y * N + x] = pixel * 0.25; // Average of 4 samples
        }
    }

    // Write PPM output
    std::ofstream out("output.bpm");
    out << "P3\n" << N << " " << N << "\n255\n";
    for (const auto& p : image) {
        out << int(255 * std::clamp(p.x, 0.0, 1.0)) << " "
            << int(255 * std::clamp(p.y, 0.0, 1.0)) << " "
            << int(255 * std::clamp(p.z, 0.0, 1.0)) << "\n";
    }
    return 0;
}