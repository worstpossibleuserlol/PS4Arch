use std::env;
use std::path::PathBuf;

fn main() {
    let manifest_dir = PathBuf::from(env::var("CARGO_MANIFEST_DIR").expect("manifest dir"));
    let default_dir = manifest_dir.join("../../build/core");
    let library_dir = env::var_os("PS4ARCH_SDK_LIBRARY_DIR")
        .map(PathBuf::from)
        .unwrap_or(default_dir);

    println!("cargo:rerun-if-env-changed=PS4ARCH_SDK_LIBRARY_DIR");
    println!("cargo:rustc-link-search=native={}", library_dir.display());
    println!("cargo:rustc-link-lib=dylib=ps4arch_sdk");

    if env::var("CARGO_CFG_TARGET_OS").as_deref() == Ok("linux") {
        println!("cargo:rustc-link-arg=-Wl,-rpath,{}", library_dir.display());
    }
}
