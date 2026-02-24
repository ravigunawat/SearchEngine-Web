function search() {
    const q = document.getElementById("query").value;

    fetch("http://localhost:18080/search?q=" + encodeURIComponent(q))
        .then(response => response.json())
        .then(data => {
            const resultsDiv = document.getElementById("results");
            resultsDiv.innerHTML = "";

            if (!data.results || data.results.length === 0) {
                resultsDiv.innerHTML = "<p>No results found</p>";
                return;
            }

            data.results.forEach(item => {
                const p = document.createElement("p");
                p.textContent = item;
                resultsDiv.appendChild(p);
            });
        })
        .catch(error => {
            console.error("Error:", error);
        });
}
