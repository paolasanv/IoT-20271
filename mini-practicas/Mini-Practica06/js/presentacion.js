// ===== Presentación automática (Boton 1) =====
// Al pulsar el botón #btnPresentacion se abre una presentación a pantalla completa
// que pasa las fotos automáticamente cada 3 segundos. Incluye controles de
// anterior/siguiente, pausa y salir, además de atajos de teclado.

// IIFE: encapsula las variables para no ensuciar el ámbito global
(function () {
    const btn = document.getElementById("btnPresentacion");
    if (!btn) return; // si la página no tiene el botón, el script no hace nada

    const INTERVALO = 3000; // ms entre fotos

    // Funciona desde index.html y desde contenido/galeria.html:
    // si la URL contiene "/contenido/", las rutas necesitan "../" para subir una carpeta
    const base = location.pathname.includes("/contenido/") ? "../" : "";

    // Igual que en galeria.js: añade aquí las fotos nuevas
    // (las rutas son relativas a la raíz del sitio; "base" las ajusta según la página)
    const carpetas = [
        {
            nombre: "Lic. Miguelito",
            ruta: "img/miguelito/",
            archivos: [
                "miguelito1.jpeg", "miguelito2.jpeg", "miguelito3.jpeg",
                "miguelito4.jpeg", "miguelito5.jpeg", "miguelito6.jpeg",
                "miguelito7.jpeg", "miguelito8.jpeg", "miguelito9.jpeg"
            ]
        },
        {
            nombre: "Los Aristogatos",
            ruta: "img/aristogatos/",
            archivos: [
                "luna0.jpeg", "michi0.jpeg", "michi1.jpeg",
                "naranjo0.jpeg", "naranjo1.jpeg"
            ]
        }
    ];

    // Se aplana la estructura en una sola lista de fotos: { src, nombre }
    const fotos = [];
    carpetas.forEach(c => c.archivos.forEach(a => {
        fotos.push({ src: base + c.ruta + a, nombre: c.nombre });
    }));

    // ---------- Estado ----------
    let overlay, img, texto, btnPausa; // elementos de la interfaz de la presentación
    let indice = 0;                    // foto mostrada actualmente
    let timer = null;                  // id del setInterval del avance automático
    let pausado = false;               // ¿está en pausa?

    // ---------- Construcción de la interfaz ----------
    // Crea (con JS, sin tocar el HTML) la capa negra a pantalla completa con la foto y los controles
    function crearOverlay() {
        // Capa que cubre toda la pantalla
        overlay = document.createElement("div");
        Object.assign(overlay.style, {
            position: "fixed", inset: "0", background: "#000",
            display: "flex", flexDirection: "column",
            alignItems: "center", justifyContent: "center",
            zIndex: "10000" // por encima de todo (incluso del gato asomado, que usa 9999)
        });

        // Imagen principal; deja 90 px libres abajo para la barra de controles
        img = document.createElement("img");
        Object.assign(img.style, {
            maxWidth: "100%", maxHeight: "calc(100% - 90px)",
            objectFit: "contain", transition: "opacity 0.4s" // transición de desvanecido
        });

        // Barra de controles anclada en la parte inferior
        const barra = document.createElement("div");
        Object.assign(barra.style, {
            position: "absolute", bottom: "0", left: "0", right: "0",
            height: "90px", display: "flex", alignItems: "center",
            justifyContent: "center", gap: "1rem", color: "#fff",
            fontFamily: "'Segoe UI', system-ui, sans-serif"
        });

        // Función auxiliar: crea un botón con estilo y una acción al hacer clic
        const boton = (etiqueta, accion) => {
            const b = document.createElement("button");
            b.type = "button";
            b.textContent = etiqueta;
            Object.assign(b.style, {
                font: "inherit", color: "#fff", background: "#1F5FA8",
                border: "2px solid #4C8FD6", borderRadius: "6px",
                padding: "0.4rem 1rem", cursor: "pointer"
            });
            b.addEventListener("click", accion);
            return b;
        };

        // Texto que indica el nombre de la carpeta y la posición (ej. "Lic. Miguelito · 3 / 14")
        texto = document.createElement("span");
        texto.style.minWidth = "180px";
        texto.style.textAlign = "center";

        // Se guarda el botón de pausa porque su texto cambia (Pausa / Reanudar)
        btnPausa = boton("⏸ Pausa", alternarPausa);

        // Orden de los controles en la barra
        barra.append(
            boton("◀", () => mover(-1)), // anterior
            btnPausa,
            boton("▶", () => mover(1)),  // siguiente
            texto,
            boton("✕ Salir", cerrar)
        );

        overlay.append(img, barra);
        document.body.appendChild(overlay);
    }

    // ---------- Mostrar la foto actual ----------
    function mostrar() {
        const f = fotos[indice];
        img.style.opacity = "0"; // desvanece la foto anterior
        // Tras 200 ms (a mitad de la transición) se cambia la imagen y se vuelve a mostrar
        setTimeout(() => {
            img.src = f.src;
            img.alt = f.nombre;
            img.style.opacity = "1";
        }, 200);
        texto.textContent = `${f.nombre} · ${indice + 1} / ${fotos.length}`;
    }

    // ---------- Avance automático ----------
    // (Re)inicia el temporizador; si está en pausa, solo lo detiene
    function programar() {
        clearInterval(timer);
        if (!pausado) timer = setInterval(() => mover(1, true), INTERVALO);
    }

    // Cambia de foto: paso = +1 (siguiente) o -1 (anterior).
    // "auto" indica que el cambio lo hizo el temporizador y no el usuario.
    function mover(paso, auto) {
        // El módulo (%) hace que sea circular: después de la última vuelve a la primera
        indice = (indice + paso + fotos.length) % fotos.length;
        mostrar();
        if (!auto) programar(); // reinicia el conteo tras un clic manual
    }

    // Pausa o reanuda el avance automático
    function alternarPausa() {
        pausado = !pausado;
        btnPausa.textContent = pausado ? "▶ Reanudar" : "⏸ Pausa";
        programar();
    }

    // ---------- Atajos de teclado ----------
    function teclas(e) {
        if (e.key === "ArrowRight") mover(1);          // → siguiente
        else if (e.key === "ArrowLeft") mover(-1);     // ← anterior
        else if (e.key === " ") { e.preventDefault(); alternarPausa(); } // espacio: pausa (sin hacer scroll)
        else if (e.key === "Escape") cerrar();         // Esc: salir
    }

    // ---------- Abrir la presentación ----------
    function abrir() {
        // Evita abrirla dos veces o sin fotos
        if (overlay || fotos.length === 0) return;
        indice = 0;
        pausado = false;
        crearOverlay();
        mostrar();
        programar();
        document.addEventListener("keydown", teclas);
        // Intenta pasar a pantalla completa (si falla, la presentación igual funciona)
        if (overlay.requestFullscreen) {
            overlay.requestFullscreen().catch(() => {});
        }
    }

    // ---------- Cerrar la presentación ----------
    function cerrar() {
        clearInterval(timer);                            // detiene el avance automático
        document.removeEventListener("keydown", teclas); // quita los atajos
        if (document.fullscreenElement) document.exitFullscreen().catch(() => {});
        if (overlay) overlay.remove();                   // elimina la interfaz del DOM
        overlay = null;                                  // permite volver a abrirla
    }

    // Si el usuario sale de pantalla completa con Esc del navegador, cerramos también
    document.addEventListener("fullscreenchange", () => {
        if (!document.fullscreenElement && overlay) cerrar();
    });

    // El botón de la página abre la presentación
    btn.addEventListener("click", abrir);
})();
