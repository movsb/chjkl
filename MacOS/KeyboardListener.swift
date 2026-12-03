import Cocoa
import ApplicationServices
import os

/// Event taps must keep running even while AppKit is busy handling menus or IPC.
final class KeyboardListener {
	private let runLoop: CFRunLoop
	private var tap: CFMachPort?
	private var source: CFRunLoopSource?
	private var remapper = Remapper()
	private let report: (Bool, Bool) -> Void
	private let logger = Logger(subsystem: "local.tao.chjkl", category: "keyboard")

	init(report: @escaping (Bool, Bool) -> Void) {
		self.report = report
		let ready = DispatchSemaphore(value: 0)
		var workerLoop: CFRunLoop!
		let thread = Thread {
			let keepAlive = Port()
			RunLoop.current.add(keepAlive, forMode: .default)
			workerLoop = CFRunLoopGetCurrent()
			ready.signal()
			CFRunLoopRun()
		}
		thread.name = "Chjkl keyboard events"
		thread.start()
		ready.wait()
		runLoop = workerLoop
	}

	func start() {
		perform {
			guard self.tap == nil else { return }
			let mask = (CGEventMask(1) << CGEventType.keyDown.rawValue) | (CGEventMask(1) << CGEventType.keyUp.rawValue)
			guard let tap = CGEvent.tapCreate(tap: .cgSessionEventTap, place: .headInsertEventTap,
				options: .defaultTap, eventsOfInterest: mask, callback: { _, type, event, context in
					guard let context else { return Unmanaged.passUnretained(event) }
					let listener = Unmanaged<KeyboardListener>.fromOpaque(context).takeUnretainedValue()
					if type == .tapDisabledByTimeout || type == .tapDisabledByUserInput {
						listener.logger.error("Keyboard tap disabled, event type: \(type.rawValue). Automatic retry stopped.")
						listener.removeTap()
						listener.reportState(working: false, failed: true)
						return Unmanaged.passUnretained(event)
					}
					guard type == .keyDown || type == .keyUp else { return Unmanaged.passUnretained(event) }
					let raw = event.flags.rawValue
					if let target = listener.remapper.translate(code: event.getIntegerValueField(.keyboardEventKeycode),
						down: type == .keyDown, flags: raw, enabled: true) {
						event.setIntegerValueField(.keyboardEventKeycode, value: target)
						event.keyboardSetUnicodeString(stringLength: 0, unicodeString: nil)
						event.flags = Remapper.arrowFlags(raw)
					}
					return Unmanaged.passUnretained(event)
				}, userInfo: Unmanaged.passUnretained(self).toOpaque()),
				let source = CFMachPortCreateRunLoopSource(kCFAllocatorDefault, tap, 0) else {
				self.logger.error("Unable to create keyboard tap")
				self.reportState(working: false, failed: true)
				return
			}
			self.tap = tap
			self.source = source
			CFRunLoopAddSource(self.runLoop, source, .defaultMode)
			CGEvent.tapEnable(tap: tap, enable: true)
			self.reportState(working: true, failed: false)
		}
	}

	func stop() {
		perform {
			self.removeTap()
			self.reportState(working: false, failed: false)
		}
	}

	private func removeTap() {
		if let tap {
			CGEvent.tapEnable(tap: tap, enable: false)
			CFMachPortInvalidate(tap)
		}
		if let source { CFRunLoopRemoveSource(runLoop, source, .defaultMode) }
		tap = nil
		source = nil
		// Balance transformed downs before removing the mapping state.
		for target in remapper.releaseMappedKeys() {
			let up = CGEvent(keyboardEventSource: nil, virtualKey: CGKeyCode(target), keyDown: false)
			up?.flags = Remapper.arrowFlags(CGEventSource.flagsState(.combinedSessionState).rawValue)
			up?.post(tap: .cgSessionEventTap)
		}
	}

	private func reportState(working: Bool, failed: Bool) {
		DispatchQueue.main.async { self.report(working, failed) }
	}

	private func perform(_ action: @escaping () -> Void) {
		CFRunLoopPerformBlock(runLoop, CFRunLoopMode.defaultMode.rawValue, action)
		CFRunLoopWakeUp(runLoop)
	}
}
