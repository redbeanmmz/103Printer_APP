plugins {
    alias(libs.plugins.android.application)
    alias(libs.plugins.kotlin.compose)
}

android {
    namespace = "cn.cms.printer"
    compileSdk = 36

    defaultConfig {
        applicationId = "com.aistudio.cmsprinter.neo2026"
        minSdk = 26
        targetSdk = 35
        versionCode = 220
        versionName = "2.2.0"
    }

    signingConfigs {
        create("standalone") {
            storeFile = rootProject.file("app/standalone-release.jks")
            storePassword = "cms2026standalone"
            keyAlias = "cms_standalone_v2"
            keyPassword = "cms2026standalone"
        }
    }

    buildTypes {
        release {
            isMinifyEnabled = false
            signingConfig = signingConfigs.getByName("standalone")
        }
    }

    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_11
        targetCompatibility = JavaVersion.VERSION_11
    }

    buildFeatures {
        compose = true
    }

    sourceSets {
        getByName("main") {
            manifest.srcFile("../AndroidApp/AndroidManifest.xml")
            java.directories.clear()
            java.directories.add("../AndroidApp/src")
            kotlin.directories.clear()
            kotlin.directories.add("../AndroidApp/kotlin")
            res.directories.clear()
            res.directories.add("../AndroidApp/res")
        }
    }
}

dependencies {
    implementation(libs.androidx.core.ktx)
    implementation(libs.androidx.lifecycle.runtime.ktx)
    implementation(libs.androidx.lifecycle.runtime.compose)
    implementation(libs.androidx.lifecycle.viewmodel.compose)
    implementation(libs.androidx.activity.compose)

    implementation(platform(libs.androidx.compose.bom))
    implementation(libs.androidx.compose.ui)
    implementation(libs.androidx.compose.ui.graphics)
    implementation(libs.androidx.compose.ui.tooling.preview)
    implementation(libs.androidx.compose.material3)
    implementation(libs.androidx.compose.material.icons.extended)
}

tasks.register<Sync>("exportStandaloneApk") {
    dependsOn("assembleRelease")
    from(layout.buildDirectory.file("outputs/apk/release/app-release.apk"))
    into(rootProject.file("AndroidApp/apk"))
    rename { "CMSPrinterWorkshop-2.2.0-standalone.apk" }
}
