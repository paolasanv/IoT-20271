function miguelito(){
    const imagen = document.getElementById("clickGato");
    const elementos = [
        {imagen: "img/miguelito/miguelito1.jpeg", sonido: "sonidos/miau1.mp3"},
        {imagen: "img/miguelito/miguelito2.jpeg", sonido: "sonidos/miau2.mp3"},
        {imagen: "img/miguelito/miguelito3.jpeg", sonido: "sonidos/gatito.mp3"},
        {imagen: "img/miguelito/miguelito4.jpeg", sonido: "sonidos/gatito.mp3"},
        {imagen: "img/miguelito/miguelito5.jpeg", sonido: "sonidos/miau3.mp3"},
        {imagen: "img/miguelito/miguelito6.jpeg", sonido: "sonidos/miau1.mp3"},
        {imagen: "img/miguelito/miguelito7.jpeg", sonido: "sonidos/miau3.mp3"},
        {imagen: "img/miguelito/miguelito8.jpeg", sonido: "sonidos/miau2.mp3"},
        {imagen: "img/miguelito/miguelito9.jpeg", sonido: "sonidos/miau1.mp3"}
    ];

    let indiceActual = 0;
    const sonido = new Audio();
    imagen.addEventListener("mouseenter", function() {
        let nuevoIndice;

        do{
            nuevoIndice = Math.floor(Math.random() * elementos.length);
        } while (nuevoIndice === indiceActual);

        indiceActual = nuevoIndice;
        const elemento = elementos[indiceActual];
        imagen.src = elemento.imagen;

        sonido.src = elemento.sonido; 
        sonido.currentTime = 0; 
        sonido.play().catch(error => { console.log("Error al reproducir:", error); });

    });
}

miguelito()