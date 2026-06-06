import UIKit

enum BlockType: Int, Codable, CaseIterable {
    case air = 0
    case grass
    case dirt
    case stone
    case sand
    case wood
    case leaves
    case water
    case planks
    case brick

    var isSolid: Bool { self != .air && self != .water }
    var displayName: String {
        switch self {
        case .air: return "Air"
        case .grass: return "Grass"
        case .dirt: return "Dirt"
        case .stone: return "Stone"
        case .sand: return "Sand"
        case .wood: return "Wood"
        case .leaves: return "Leaves"
        case .water: return "Water"
        case .planks: return "Planks"
        case .brick: return "Brick"
        }
    }
    var color: UIColor {
        switch self {
        case .air: return .clear
        case .grass: return UIColor(red: 0.28, green: 0.72, blue: 0.22, alpha: 1)
        case .dirt: return UIColor(red: 0.48, green: 0.29, blue: 0.15, alpha: 1)
        case .stone: return UIColor(red: 0.48, green: 0.48, blue: 0.5, alpha: 1)
        case .sand: return UIColor(red: 0.88, green: 0.80, blue: 0.46, alpha: 1)
        case .wood: return UIColor(red: 0.46, green: 0.27, blue: 0.12, alpha: 1)
        case .leaves: return UIColor(red: 0.18, green: 0.56, blue: 0.2, alpha: 0.82)
        case .water: return UIColor(red: 0.12, green: 0.35, blue: 0.95, alpha: 0.55)
        case .planks: return UIColor(red: 0.75, green: 0.52, blue: 0.28, alpha: 1)
        case .brick: return UIColor(red: 0.62, green: 0.2, blue: 0.16, alpha: 1)
        }
    }
}
