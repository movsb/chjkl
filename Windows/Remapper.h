#pragma once
#include <map>
#include <optional>
#include <vector>

namespace chjkl {
struct KeyStroke {
	int key;
	bool down;
	bool extended = false;
	bool operator==(const KeyStroke&) const = default;
};
using Events = std::vector<KeyStroke>;
class Remapper {
	std::map<int, int> held;
	bool rightDown = false, forwarded = false, used = false;
public:
	static constexpr int rightAlt = 0xA5;
	bool enabled = true;
	// nullopt passes the original event through; an empty vector suppresses it.
	std::optional<Events> process(int key, bool down, bool extended = false) {
		if (key == rightAlt) {
			if (down) {
				if (rightDown) return Events{};
				if (!enabled) return std::nullopt;
				rightDown = true;
				forwarded = used = false;
				return Events{};
			}
			if (!rightDown) return std::nullopt;
			rightDown = false;
			if (forwarded) return Events{{rightAlt, false, true}};
			if (used) return Events{};
			return Events{{rightAlt, true, true}, {rightAlt, false, true}};
		}
		if (auto it = held.find(key); it != held.end()) {
			int target = it->second;
			if (!down) held.erase(it);
			if (target == key) return std::nullopt;
			return Events{{target, down, true}};
		}
		if (!down) return std::nullopt;
		int target = key;
		switch (key) {
		case 0x48: target = 0x25; break;
		case 0x4A: target = 0x28; break;
		case 0x4B: target = 0x26; break;
		case 0x4C: target = 0x27; break;
		}
		if (enabled && rightDown && !forwarded && target != key) {
			held[key] = target;
			used = true;
			return Events{{target, true, true}};
		}
		held[key] = key;
		bool modifier = key == 0x10 || key == 0x11 || key == 0x12 || (key >= 0xA0 && key <= 0xA5);
		if (rightDown && !forwarded && !modifier) {
			forwarded = true;
			return Events{{rightAlt, true, true}, {key, true, extended}};
		}
		return std::nullopt;
	}
	Events release() {
		Events events;
		for (auto [key, target] : held)
			if (key != target) events.push_back({target, false, true});
		if (forwarded) events.push_back({rightAlt, false, true});
		held.clear();
		rightDown = forwarded = used = false;
		return events;
	}
};
}
