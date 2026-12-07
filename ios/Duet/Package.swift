// swift-tools-version: 6.2

import PackageDescription

let simulator = Context.environment["ACORN_PLATFORM"] == "simulator"
let rustLib = Context.packageDirectory + "/rust/target/" + (simulator ? "aarch64-apple-ios-sim" : "aarch64-apple-ios") + "/release"

let package = Package(
    name: "Duet",
    platforms: [
        .iOS("26.1"),
        .macOS(.v15),
    ],
    products: [
        .library(name: "Duet", targets: ["DuetApp"]),
        .library(name: "DuetUI", targets: ["DuetUI"]),
    ],
    dependencies: [
        .package(path: "../../../acorn/AcornKit"),
    ],
    targets: [
        .target(
            name: "DuetApp",
            dependencies: ["DuetUI", "AcornKit"],
            swiftSettings: [.swiftLanguageMode(.v5)],
            linkerSettings: [
                .unsafeFlags(["-L", rustLib]),
                .linkedLibrary("duet_ios"),
                .linkedFramework("Security"),
                .linkedFramework("CoreFoundation"),
                .linkedFramework("AudioToolbox"),
                .linkedFramework("CoreAudio"),
            ]
        ),
        .target(
            name: "DuetUI",
            dependencies: ["AcornKit", "DuetClient"],
            swiftSettings: [.swiftLanguageMode(.v5)]
        ),
        .target(
            name: "DuetClient",
            dependencies: ["DuetClientFFI"],
            swiftSettings: [.swiftLanguageMode(.v5)]
        ),
        .target(name: "DuetClientFFI"),
    ]
)
