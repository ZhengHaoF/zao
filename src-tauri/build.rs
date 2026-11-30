fn main() {
    // 强制重跑：图标（icons/icon.ico）更新后需要重新嵌入 exe 资源
    println!("cargo:rerun-if-changed=icons/icon.ico");
    println!("cargo:rerun-if-changed=icons/icon.png");
    tauri_build::build()
}
