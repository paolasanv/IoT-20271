function galeria(){
	const galeria = document.getElementById("galeria");
	for (let i = 1; i <= 9; i++) {
	    const tarjeta = document.createElement("figure");
	    tarjeta.className = "tarjeta";
	    tarjeta.innerHTML = `
		<img 
		    src="../img/miguelito/miguelito${i}.jpeg"
		    alt="Lic. Miguelito ${i}"
		    width="480"
		    height="320"
		>
	    `;

	    galeria.appendChild(tarjeta);
	}
}

galeria()