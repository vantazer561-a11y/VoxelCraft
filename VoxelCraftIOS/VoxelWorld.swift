import SceneKit

struct BlockPosition: Hashable, Codable {
    let x: Int
    let y: Int
    let z: Int
}

final class VoxelWorld {
    let scene = SCNScene()
    private var blocks: [BlockPosition: BlockType] = [:]
    private var nodes: [BlockPosition: SCNNode] = [:]
    private let size = 24
    private let maxHeight = 10
    private let saveKey = "VoxelCraftNativeWorldSlot0"

    init() {
        scene.background.contents = UIColor(red: 0.52, green: 0.78, blue: 1.0, alpha: 1)
        setupLights()
        generateTerrain()
        load()
        rebuildVisibleWorld()
    }

    func block(at p: BlockPosition) -> BlockType { blocks[p] ?? .air }

    func setBlock(_ type: BlockType, at p: BlockPosition, save: Bool = true) {
        if type == .air { blocks.removeValue(forKey: p) } else { blocks[p] = type }
        updateNode(at: p)
        if save { persist() }
    }

    func breakBlock(from camera: SCNNode) -> BlockType? {
        guard let hit = raycast(camera: camera) else { return nil }
        let type = block(at: hit)
        guard type != .air && type != .water else { return nil }
        setBlock(.air, at: hit)
        return type
    }

    func placeBlock(_ type: BlockType, from camera: SCNNode) -> Bool {
        guard type != .air, let hit = raycast(camera: camera) else { return false }
        let forward = camera.presentation.worldFront
        let target = BlockPosition(
            x: hit.x + (abs(forward.x) > 0.45 ? (forward.x < 0 ? -1 : 1) : 0),
            y: hit.y + (abs(forward.z) > 0.45 ? (forward.z < 0 ? -1 : 1) : 0),
            z: hit.z + (forward.y > 0.45 ? 1 : 0)
        )
        guard block(at: target) == .air else { return false }
        setBlock(type, at: target)
        return true
    }

    private func setupLights() {
        let sun = SCNNode()
        sun.light = SCNLight()
        sun.light?.type = .directional
        sun.light?.intensity = 950
        sun.eulerAngles = SCNVector3(-Float.pi / 3, Float.pi / 4, 0)
        scene.rootNode.addChildNode(sun)

        let ambient = SCNNode()
        ambient.light = SCNLight()
        ambient.light?.type = .ambient
        ambient.light?.intensity = 450
        ambient.light?.color = UIColor(white: 0.72, alpha: 1)
        scene.rootNode.addChildNode(ambient)
    }

    private func generateTerrain() {
        for x in -size...size {
            for y in -size...size {
                let h = 3 + Int((sin(Double(x) * 0.32) + cos(Double(y) * 0.27)) * 1.8) + Int.random(in: 0...2)
                for z in 0...max(1, min(maxHeight, h)) {
                    let type: BlockType = z == h ? .grass : (z > h - 3 ? .dirt : .stone)
                    blocks[BlockPosition(x: x, y: y, z: z)] = type
                }
                if h < 3 {
                    blocks[BlockPosition(x: x, y: y, z: 3)] = .water
                }
                if Int.random(in: 0..<100) == 1 && h > 4 {
                    addTree(x: x, y: y, ground: h + 1)
                }
            }
        }
    }

    private func addTree(x: Int, y: Int, ground: Int) {
        for z in ground..<(ground + 4) { blocks[BlockPosition(x: x, y: y, z: z)] = .wood }
        for lx in -2...2 { for ly in -2...2 { for lz in 3...5 {
            if abs(lx) + abs(ly) + max(0, lz - 4) <= 4 {
                blocks[BlockPosition(x: x + lx, y: y + ly, z: ground + lz)] = .leaves
            }
        }} }
    }

    private func rebuildVisibleWorld() {
        for key in blocks.keys { updateNode(at: key) }
    }

    private func updateNode(at p: BlockPosition) {
        nodes[p]?.removeFromParentNode()
        nodes[p] = nil
        let type = block(at: p)
        guard type != .air else { return }
        let box = SCNBox(width: 1, height: 1, length: 1, chamferRadius: 0)
        let mat = SCNMaterial()
        mat.diffuse.contents = type.color
        mat.locksAmbientWithDiffuse = true
        if type == .water || type == .leaves { mat.blendMode = .alpha; mat.isDoubleSided = true }
        box.materials = [mat]
        let node = SCNNode(geometry: box)
        node.position = SCNVector3(Float(p.x), Float(p.z), Float(p.y))
        scene.rootNode.addChildNode(node)
        nodes[p] = node
    }

    private func raycast(camera: SCNNode) -> BlockPosition? {
        let start = camera.presentation.worldPosition
        let dir = camera.presentation.worldFront
        for i in 1...80 {
            let t = Float(i) * 0.15
            let p = SCNVector3(start.x + dir.x * t, start.y + dir.y * t, start.z + dir.z * t)
            let bp = BlockPosition(x: Int(round(p.x)), y: Int(round(p.z)), z: Int(round(p.y)))
            if block(at: bp) != .air { return bp }
        }
        return nil
    }

    private func persist() {
        let data = try? JSONEncoder().encode(blocks)
        UserDefaults.standard.set(data, forKey: saveKey)
    }

    private func load() {
        guard let data = UserDefaults.standard.data(forKey: saveKey), let saved = try? JSONDecoder().decode([BlockPosition: BlockType].self, from: data) else { return }
        blocks = saved
    }
}
