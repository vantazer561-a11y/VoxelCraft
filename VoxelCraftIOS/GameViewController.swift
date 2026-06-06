import UIKit
import SceneKit

final class GameViewController: UIViewController {
    private let world = VoxelWorld()
    private let inventory = Inventory()
    private let sceneView = SCNView()
    private let cameraNode = SCNNode()
    private let status = UILabel()
    private var selected: BlockType = .dirt
    private var yaw: Float = 0
    private var pitch: Float = -0.25
    private var moveForward: Float = 0
    private var moveRight: Float = 0
    private var lastPan: CGPoint = .zero

    override func viewDidLoad() {
        super.viewDidLoad()
        view.backgroundColor = .black
        setupScene()
        setupHUD()
        Timer.scheduledTimer(withTimeInterval: 1.0 / 60.0, repeats: true) { [weak self] _ in self?.tick() }
    }

    private func setupScene() {
        sceneView.frame = view.bounds
        sceneView.autoresizingMask = [.flexibleWidth, .flexibleHeight]
        sceneView.scene = world.scene
        sceneView.preferredFramesPerSecond = 60
        view.addSubview(sceneView)

        cameraNode.camera = SCNCamera()
        cameraNode.camera?.fieldOfView = 72
        cameraNode.position = SCNVector3(0, 9, 10)
        world.scene.rootNode.addChildNode(cameraNode)
        sceneView.pointOfView = cameraNode

        let pan = UIPanGestureRecognizer(target: self, action: #selector(lookPan(_:)))
        sceneView.addGestureRecognizer(pan)
    }

    private func setupHUD() {
        status.frame = CGRect(x: 16, y: 16, width: 460, height: 40)
        status.textColor = .white
        status.font = .boldSystemFont(ofSize: 18)
        status.shadowColor = .black
        status.shadowOffset = CGSize(width: 1, height: 1)
        view.addSubview(status)

        addButton("▲", x: 95, y: view.bounds.height - 170) { [weak self] down in self?.moveForward = down ? 1 : 0 }
        addButton("▼", x: 95, y: view.bounds.height - 82) { [weak self] down in self?.moveForward = down ? -1 : 0 }
        addButton("◀", x: 20, y: view.bounds.height - 126) { [weak self] down in self?.moveRight = down ? -1 : 0 }
        addButton("▶", x: 170, y: view.bounds.height - 126) { [weak self] down in self?.moveRight = down ? 1 : 0 }
        addTapButton("Break", x: view.bounds.width - 190, y: view.bounds.height - 175) { [weak self] in self?.breakBlock() }
        addTapButton("Place", x: view.bounds.width - 190, y: view.bounds.height - 90) { [weak self] in self?.placeBlock() }
        addTapButton("Next", x: view.bounds.width - 370, y: view.bounds.height - 90) { [weak self] in self?.nextBlock() }
        addTapButton("Wood > Planks", x: 20, y: 70) { [weak self] in _ = self?.inventory.craftPlanks(); self?.refreshStatus() }
        addTapButton("Stone > Brick", x: 20, y: 125) { [weak self] in _ = self?.inventory.craftBrick(); self?.refreshStatus() }
        refreshStatus()
    }

    private func addButton(_ title: String, x: CGFloat, y: CGFloat, action: @escaping (Bool) -> Void) {
        let button = makeButton(title, x: x, y: y, w: 64, h: 64)
        button.addAction(UIAction { _ in action(true) }, for: .touchDown)
        button.addAction(UIAction { _ in action(false) }, for: [.touchUpInside, .touchUpOutside, .touchCancel])
    }

    private func addTapButton(_ title: String, x: CGFloat, y: CGFloat, action: @escaping () -> Void) {
        let button = makeButton(title, x: x, y: y, w: 155, h: 56)
        button.addAction(UIAction { _ in action() }, for: .touchUpInside)
    }

    @discardableResult private func makeButton(_ title: String, x: CGFloat, y: CGFloat, w: CGFloat, h: CGFloat) -> UIButton {
        let b = UIButton(type: .system)
        b.frame = CGRect(x: x, y: y, width: w, height: h)
        b.autoresizingMask = [.flexibleTopMargin, .flexibleLeftMargin, .flexibleRightMargin]
        b.setTitle(title, for: .normal)
        b.tintColor = .white
        b.titleLabel?.font = .boldSystemFont(ofSize: 16)
        b.backgroundColor = UIColor.black.withAlphaComponent(0.45)
        b.layer.cornerRadius = 12
        view.addSubview(b)
        return b
    }

    @objc private func lookPan(_ gesture: UIPanGestureRecognizer) {
        let p = gesture.translation(in: sceneView)
        if gesture.state == .began { lastPan = p }
        let dx = Float(p.x - lastPan.x)
        let dy = Float(p.y - lastPan.y)
        lastPan = p
        yaw -= dx * 0.006
        pitch -= dy * 0.006
        pitch = max(-1.2, min(1.0, pitch))
    }

    private func tick() {
        cameraNode.eulerAngles = SCNVector3(pitch, yaw, 0)
        let speed: Float = 0.09
        let forward = SCNVector3(-sin(yaw), 0, -cos(yaw))
        let right = SCNVector3(cos(yaw), 0, -sin(yaw))
        cameraNode.position.x += (forward.x * moveForward + right.x * moveRight) * speed
        cameraNode.position.z += (forward.z * moveForward + right.z * moveRight) * speed
    }

    private func breakBlock() {
        if let block = world.breakBlock(from: cameraNode) { inventory.add(block) }
        refreshStatus()
    }

    private func placeBlock() {
        guard inventory.consume(selected) else { refreshStatus(); return }
        if !world.placeBlock(selected, from: cameraNode) { inventory.add(selected) }
        refreshStatus()
    }

    private func nextBlock() {
        let options: [BlockType] = [.grass, .dirt, .stone, .sand, .wood, .leaves, .water, .planks, .brick]
        let idx = options.firstIndex(of: selected) ?? 0
        selected = options[(idx + 1) % options.count]
        refreshStatus()
    }

    private func refreshStatus() {
        status.text = "Selected: \(selected.displayName) x\(inventory.count(selected))"
    }
}
