#include "Remapper.h"
#include <iostream>
#include <stdexcept>
using namespace chjkl;
void expect(std::optional<Events> actual, Events expected = {}) {
	if (!actual || *actual != expected) throw std::runtime_error("Unexpected mapping");
}
void pass(std::optional<Events> actual) {
	if (actual) throw std::runtime_error("Expected passthrough");
}
int main() {
	constexpr int alt = Remapper::rightAlt;
	for (auto [key, arrow] : std::map<int, int>{{0x48,0x25}, {0x4A,0x28}, {0x4B,0x26}, {0x4C,0x27}}) {
		Remapper r;
		expect(r.process(alt, true));
		expect(r.process(key, true), {{arrow, true, true}});
		expect(r.process(key, true), {{arrow, true, true}});
		expect(r.process(alt, false));
		r.enabled = false;
		expect(r.process(key, false), {{arrow, false, true}});
	}
	Remapper otherModifiers;
	pass(otherModifiers.process(0xA4, true)); // Left Alt remains unchanged.
	pass(otherModifiers.process(0x5C, true)); // Right Win no longer activates mapping.
	pass(otherModifiers.process(0x4C, true));
	pass(otherModifiers.process(0x4C, false));
	pass(otherModifiers.process(0x5C, false));
	pass(otherModifiers.process(0xA4, false));
	Remapper solo;
	expect(solo.process(alt, true));
	expect(solo.process(alt, false), {{alt,true,true}, {alt,false,true}});
	Remapper shortcut;
	expect(shortcut.process(alt, true));
	expect(shortcut.process(0x45, true), {{alt,true,true}, {0x45,true}});
	pass(shortcut.process(0x45, false));
	pass(shortcut.process(0x48, true));
	expect(shortcut.process(alt, false), {{alt,false,true}});
	Remapper held;
	pass(held.process(0x48, true));
	expect(held.process(alt, true));
	pass(held.process(0x48, true));
	pass(held.process(0x48, false));
	pass(held.process(0xA0, true));
	expect(held.process(0x4C, true), {{0x27,true,true}});
	expect(held.release(), {{0x27,false,true}});
	Remapper paused;
	paused.enabled = false;
	pass(paused.process(alt,true));
	pass(paused.process(0x48,true));
	pass(paused.process(alt,false));
	std::cout << "Windows remapper checks passed\n";
}
