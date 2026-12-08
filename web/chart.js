const tideData = {{TIDE_DATA}};
const mh1Minutes = {{MH1_MINUTES}};
const bm1Minutes = {{BM1_MINUTES}};
const mh2Minutes = {{MH2_MINUTES}};
const bm2Minutes = {{BM2_MINUTES}};

/* Trouve l'index du label le plus proche d'un nombre de minutes depuis minuit. */
function nearestLabelIndex(minutes) {
    const labels = tideData.map(d => d.x);
    let bestIdx = 0;
    let bestDiff = 1440;
    labels.forEach((label, idx) => {
        const parts = label.split(':');
        const labelMinutes = parseInt(parts[0], 10) * 60 + parseInt(parts[1], 10);
        const diff = Math.abs(labelMinutes - minutes);
        if (diff < bestDiff) {
            bestDiff = diff;
            bestIdx = idx;
        }
    });
    return bestIdx;
}

/* Formate un nombre de minutes depuis minuit en HH:MM. */
function formatMinutes(minutes) {
    const h = Math.floor(minutes / 60).toString().padStart(2, '0');
    const m = (minutes % 60).toString().padStart(2, '0');
    return h + ':' + m;
}

const ctx = document.getElementById('tideChart').getContext('2d');
new Chart(ctx, {
    type: 'line',
    data: {
        labels: tideData.map(d => d.x),
        datasets: [{
            label: 'Hauteur de marée (relative)',
            data: tideData.map(d => d.y),
            borderColor: 'rgba(75, 192, 192, 1)',
            backgroundColor: 'rgba(75, 192, 192, 0.2)',
            fill: true,
            tension: 0.4,
            pointRadius: 0
        }]
    },
    options: {
        responsive: true,
        animation: false,
        scales: {
            x: { title: { display: true, text: 'Heure' } },
            y: { title: { display: true, text: 'Hauteur relative' }, min: 0, max: 1.2 }
        },
        plugins: {
            title: { display: true, text: '{{CHART_TITLE}}' }
        }
    },
    plugins: [{
        id: 'tide-events',
        afterDraw(chart) {
            const c = chart.ctx;
            const xAxis = chart.scales.x;
            const yAxis = chart.scales.y;
            if (!xAxis || !yAxis) return;
            const top = yAxis.top;
            const bottom = yAxis.bottom;
            const left = xAxis.left;
            const right = xAxis.right;
            const nTicks = chart.data.labels.length;

            const events = [
                { minutes: mh1Minutes, label: 'MH1', color: 'rgba(220, 53, 69, 0.9)' },
                { minutes: bm1Minutes, label: 'BM1', color: 'rgba(25, 135, 84, 0.9)' },
                { minutes: mh2Minutes, label: 'MH2', color: 'rgba(220, 53, 69, 0.9)' },
                { minutes: bm2Minutes, label: 'BM2', color: 'rgba(25, 135, 84, 0.9)' }
            ];

            events.forEach(evt => {
                /* Ignorer les valeurs hors intervalle valide */
                if (evt.minutes < 0 || evt.minutes >= 1440) {
                    return;
                }

                const idx = nearestLabelIndex(evt.minutes);
                /* Calcul manuel de la position X : proportionnelle à l'index */
                const x = left + (idx / (nTicks - 1)) * (right - left);
                const h = Math.floor(evt.minutes / 60).toString().padStart(2, '0');
                const m = (evt.minutes % 60).toString().padStart(2, '0');

                /* Ligne verticale pointillée */
                c.save();
                c.strokeStyle = evt.color;
                c.lineWidth = 2;
                c.setLineDash([6, 4]);
                c.beginPath();
                c.moveTo(x, top);
                c.lineTo(x, bottom);
                c.stroke();
                c.setLineDash([]);
                c.restore();

                /* Libellé de l'événement juste au-dessus de l'axe X, avec fond opaque
                   pour éviter le chevauchement avec les labels des tics de l'axe X. */
                const labelText = evt.label + ' ' + h + ':' + m;
                c.save();
                c.fillStyle = evt.color;
                c.font = 'bold 12px sans-serif';
                c.textAlign = 'center';
                const textWidth = c.measureText(labelText).width;
                const pad = 4;
                const labelY = bottom - 8;
                c.fillStyle = 'rgba(255, 255, 255, 0.9)';
                c.fillRect(x - textWidth / 2 - pad, labelY - 10, textWidth + pad * 2, 14);
                c.fillStyle = evt.color;
                c.fillText(labelText, x, labelY);
                c.restore();
            });
        }
    }]
});
