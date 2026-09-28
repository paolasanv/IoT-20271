// ===== Gato que se asoma por los bordes =====
// Muestra una imagen de un gato que aparece de forma aleatoria por alguno de los
// cuatro bordes de la pantalla, se asoma un momento y se esconde. Repite el ciclo
// indefinidamente. Al hacer clic sobre él se abre la página sorpresa.

// Se envuelve todo en una función autoejecutable (IIFE) para no contaminar
// el ámbito global con variables.
(function () {
    // ---------- Configuración ----------
    const TAM = 150;                 // tamaño del gato (px)
    const VISIBLE = 0.5;             // qué tanto se asoma (50%: la cabeza)
    const IMAGEN = "../img/nada feo.png"; // PNG con fondo transparente y la cabeza arriba
    const PAGINA_SORPRESA = "sorpresa.html"; // página que se abre al hacer clic en el gato

    // ---------- Creación del elemento del gato ----------
    const gato = document.createElement("img");

    // Estilos aplicados directamente con JS (no depende del CSS externo)
    Object.assign(gato.style, {
        position: "fixed",           // fijo respecto a la ventana, no se mueve con el scroll
        width: TAM + "px",
        height: TAM + "px",
        objectFit: "contain",        // la imagen se ajusta sin deformarse
        objectPosition: "top",       // se alinea arriba (donde está la cabeza)
        cursor: "pointer",           // manito al pasar el mouse
        zIndex: "9999",              // por encima de casi todo lo demás
        transition: "transform 0.6s ease-out", // animación suave del movimiento
        opacity: "0"                 // empieza invisible
    });
    gato.alt = "Un gato asomándose"; // texto alternativo (accesibilidad)
    gato.src = IMAGEN;
    document.body.appendChild(gato); // se agrega al final del <body>

    // Al hacer clic en el gato, abre la página sorpresa en una pestaña nueva
    gato.addEventListener("click", () => {
        window.open(PAGINA_SORPRESA, "_blank");
    });

    // ---------- Utilidades ----------
    // Devuelve un número decimal aleatorio entre min y max
    const aleatorio = (min, max) => min + Math.random() * (max - min);

    // Porcentajes de desplazamiento usados en translate():
    const oculto = 100;                          // % fuera de pantalla (totalmente escondido)
    const asomado = 100 - VISIBLE * 100;         // % fuera cuando asoma la cabeza (50%)

    // ---------- Definición de los bordes ----------
    // Cada borde define:
    //  - colocar():  posición CSS del gato (pegado al borde y en un punto aleatorio del mismo)
    //  - transform(p): desplazamiento p% hacia afuera + rotación para que la cabeza apunte al centro
    const bordes = [
        { // abajo: la cabeza mira hacia arriba (sin rotar)
            colocar: () => ({ bottom: "0", top: "auto", right: "auto", left: aleatorio(5, 90) + "vw" }),
            transform: (p) => `translateY(${p}%) rotate(0deg)`
        },
        { // arriba: se voltea 180° para que la cabeza mire hacia abajo
            colocar: () => ({ top: "0", bottom: "auto", right: "auto", left: aleatorio(5, 90) + "vw" }),
            transform: (p) => `translateY(${-p}%) rotate(180deg)`
        },
        { // izquierda: rota 90° para que la cabeza mire hacia la derecha
            colocar: () => ({ left: "0", right: "auto", bottom: "auto", top: aleatorio(5, 85) + "vh" }),
            transform: (p) => `translateX(${-p}%) rotate(90deg)`
        },
        { // derecha: rota -90° para que la cabeza mire hacia la izquierda
            colocar: () => ({ right: "0", left: "auto", bottom: "auto", top: aleatorio(5, 85) + "vh" }),
            transform: (p) => `translateX(${p}%) rotate(-90deg)`
        }
    ];

    // ---------- Ciclo principal ----------
    // Un ciclo completo: elegir borde → aparecer → asomarse → esconderse → esperar → repetir
    function asomar() {
        // Elige un borde al azar
        const borde = bordes[Math.floor(Math.random() * bordes.length)];

        // 1) Colocarlo oculto (fuera de pantalla), sin animación, para que no "salte" visiblemente
        gato.style.transition = "none";
        Object.assign(gato.style, borde.colocar());
        gato.style.transform = borde.transform(oculto);
        gato.style.opacity = "1";

        // 2) Asomarse: se usan dos requestAnimationFrame anidados para asegurar que el
        //    navegador ya aplicó la posición oculta antes de activar la animación
        requestAnimationFrame(() => {
            requestAnimationFrame(() => {
                gato.style.transition = "transform 0.6s ease-out";
                gato.style.transform = borde.transform(asomado);
            });
        });

        // 3) Esconderse tras un tiempo aleatorio (1.2 a 2.5 s asomado)
        setTimeout(() => {
            gato.style.transform = borde.transform(oculto);

            // Espera a que termine la animación de ocultarse (700 ms)
            setTimeout(() => {
                gato.style.opacity = "0";
                // 4) Espera entre 1.5 y 5 s y vuelve a empezar
                setTimeout(asomar, aleatorio(1500, 5000));
            }, 700);
        }, aleatorio(1200, 2500));
    }

    // Primera aparición: 2 segundos después de cargar la página
    setTimeout(asomar, 2000);
})();
