//! Módulo de perfiles de arquitectura y capacidades de hardware.
//! Gestiona la compatibilidad GPUI y las capacidades del motor de renderizado.
use std::fmt;

#[derive(Debug, Clone, Copy, PartialEq)]
pub enum DeviceProfile {
    /// Perfil mínimo para dispositivos móviles (arm64).
    /// Desactiva funciones de alto consumo de CPU y usa renderizado simplificado.
    MobileMinimal,
    /// Perfil completo para escritorio (RISC-V64, arm64).
    /// Habilita todas las capacidades de GPUI y aceleración completa de WebView.
    DesktopFull,
}

impl fmt::Display for DeviceProfile {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self.clone() {
            DeviceProfile::MobileMinimal => write!(f, "MobileMinimal"),
            DeviceProfile::DesktopFull => write!(f, "DesktopFull"),
        }
    }
}

pub struct GraphicsContext {
    pub profile: DeviceProfile,
    pub hardware_acceleration: bool,
    pub webview_engine_type: String,
}

impl GraphicsContext {
    /// Determina el perfil basándose en la arquitectura del sistema.
    /// En producción, esto será detectado por macros de compilación (cfg).
    pub fn detect_current_profile() -> Self {
        // Simulación de detección: 
        // En producción: use cfg!(target_arch = "...")
        let profile = DeviceProfile::DesktopFull; // Default para desarrollo

        let hardware_acceleration = match profile {
            DeviceProfile::MobileMinimal => false, // Limitamos para móviles
            DeviceProfile::DesktopFull => true,
        };

        let webview_engine_type = match profile {
            DeviceProfile::MobileMinimal => "lightweight_browser".to_string(),
            DeviceProfile::DesktopFull => "full_chromium_bridge".to_string(),
        };

        Self {
            profile,
            hardware_acceleration,
            webview_engine_type,
        }
    }

    pub fn is_gpu_accelerated(&self) -> bool {
        self.hardware_acceleration
    }
}
