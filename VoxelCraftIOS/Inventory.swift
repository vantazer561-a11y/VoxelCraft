import Foundation

final class Inventory {
    private(set) var items: [BlockType: Int] = [:]

    init() {
        add(.dirt, 24)
        add(.stone, 12)
        add(.wood, 8)
    }

    func add(_ block: BlockType, _ count: Int = 1) {
        guard block != .air, count > 0 else { return }
        items[block, default: 0] += count
    }

    func consume(_ block: BlockType, _ count: Int = 1) -> Bool {
        guard block != .air, count > 0, items[block, default: 0] >= count else { return false }
        items[block, default: 0] -= count
        return true
    }

    func count(_ block: BlockType) -> Int { items[block, default: 0] }

    func craftPlanks() -> Bool {
        guard consume(.wood, 1) else { return false }
        add(.planks, 4)
        return true
    }

    func craftBrick() -> Bool {
        guard consume(.stone, 4) else { return false }
        add(.brick, 1)
        return true
    }
}
