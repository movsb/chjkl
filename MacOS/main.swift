import Cocoa
import ApplicationServices
import ServiceManagement

final class AppDelegate: NSObject, NSApplicationDelegate {
	private var item: NSStatusItem!
	private var status = NSMenuItem(title: "", action: nil, keyEquivalent: "")
	private var toggle = NSMenuItem(title: "", action: #selector(toggleMapping), keyEquivalent: "")
	private var login = NSMenuItem(title: "登录时启动", action: #selector(toggleLogin), keyEquivalent: "")
	private var timer: Timer?
	private var enabled = true
	private var working = false
	private var failed = false
	private lazy var listener = KeyboardListener { [weak self] working, failed in
		guard let self else { return }
		self.working = working
		self.failed = failed
		self.refresh()
	}

	func applicationDidFinishLaunching(_ notification: Notification) {
		item = NSStatusBar.system.statusItem(withLength: NSStatusItem.variableLength)
		let menu = NSMenu()
		menu.addItem(NSMenuItem(title: "右⌘+HJKL 改为 Vim 风格的方向键", action: nil, keyEquivalent: ""))
		menu.addItem(status)
		menu.addItem(.separator())
		for entry in [toggle,
					  NSMenuItem(title: "授权辅助功能…", action: #selector(openPermissions), keyEquivalent: ""),
					  NSMenuItem(title: "重试监听", action: #selector(retry), keyEquivalent: ""), login,
					  NSMenuItem(title: "退出", action: #selector(quit), keyEquivalent: "q")] {
			entry.target = self
			menu.addItem(entry)
		}
		item.menu = menu
		retry()
		timer = Timer.scheduledTimer(withTimeInterval: 3, repeats: true) { [weak self] _ in self?.checkListener() }
		NSWorkspace.shared.notificationCenter.addObserver(self, selector: #selector(checkListener), name: NSWorkspace.didWakeNotification, object: nil)
	}

	@objc private func retry() {
		failed = false
		checkListener()
	}

	@objc private func checkListener() {
		if enabled && !failed && AXIsProcessTrusted() { listener.start() }
		refresh()
	}

	private func refresh() {
		item.button?.title = !enabled ? "⌘Ⅱ" : working ? "⌘↔" : "⌘!"
		status.title = !enabled ? "映射已暂停，键盘监听已停止" : failed ? "监听异常，已停止：请手动重试" : working ? "监听已启用" : "未监听：请授权辅助功能后重试"
		toggle.title = enabled ? "暂停映射" : "启用映射"
		login.state = SMAppService.mainApp.status == .enabled ? .on : .off
	}

	@objc private func toggleMapping() {
		enabled.toggle()
		if enabled { retry() }
		else { listener.stop(); refresh() }
	}
	@objc private func openPermissions() {
		let options = [kAXTrustedCheckOptionPrompt.takeUnretainedValue() as String: true] as CFDictionary
		_ = AXIsProcessTrustedWithOptions(options)
		NSWorkspace.shared.open(URL(string: "x-apple.systempreferences:com.apple.preference.security?Privacy_Accessibility")!)
	}
	@objc private func toggleLogin() {
		do {
			if SMAppService.mainApp.status == .enabled { try SMAppService.mainApp.unregister() }
			else { try SMAppService.mainApp.register() }
		} catch {
			let alert = NSAlert()
			alert.messageText = "无法更改登录启动"
			alert.informativeText = error.localizedDescription
			alert.runModal()
		}
		refresh()
	}
	@objc private func quit() { NSApp.terminate(nil) }
}

let app = NSApplication.shared
let delegate = AppDelegate()
app.setActivationPolicy(.accessory)
app.delegate = delegate
app.run()
