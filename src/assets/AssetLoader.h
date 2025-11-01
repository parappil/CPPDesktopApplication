#ifndef ASSETLOADER_H
#define ASSETLOADER_H

#include <memory>
#include <map>
#include <vector>
#include <QString>
#include <QDebug>

#include "Mesh.h"
#include "Material.h"
#include "Texture.h"

// Static utility class for loading/generating assets
class AssetLoader {
public:
    // Generate primitive meshes
    static std::unique_ptr<Mesh> createCubeMesh();
    static std::unique_ptr<Mesh> createSphereMesh(int segments = 20, int rings = 20);

    // Create default materials
    static std::shared_ptr<Material> createDefaultMaterial();
    static std::shared_ptr<Material> createRedMaterial();
    static std::shared_ptr<Material> createBlueMaterial();

    // Texture loading (caches textures to avoid re-loading)
    static std::shared_ptr<Texture> getTexture(const QString& filePath);

private:
    AssetLoader() = delete; // Static class, no instantiation
    static std::map<QString, std::shared_ptr<Texture>> s_textureCache;
};

#endif // ASSETLOADER_H