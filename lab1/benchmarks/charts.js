const groups = new Map();
const number = new Intl.NumberFormat('ru-RU', { maximumFractionDigits: 3 });
const format = value => number.format(value);
const colors = { TreeDictionary: '#08736c', 'std::map': '#2857ad', AVLTree: '#6848a2' };
const comparison = document.querySelector('#comparison');
const individual = document.querySelector('#individual');
const operations = document.querySelector('#operations');

for (const row of document.querySelector('#results').rows) {
    const [operation, model, size, count, median, minimum, maximum] =
        Array.from(row.cells, cell => cell.textContent.trim());
    if (!groups.has(operation)) groups.set(operation, new Map());
    const series = groups.get(operation);
    if (!series.has(model)) series.set(model, []);
    series.get(model).push({ size: Number(size), count: Number(count), median: Number(median),
                             minimum: Number(minimum), maximum: Number(maximum) });
}

function chart(operation, model, points, control, minSize, maxSize, maxTime) {
    const left = 68, right = 530, top = 18, bottom = 207;
    const logMin = Math.log10(minSize), logMax = Math.log10(maxSize);
    const x = size => left + (right - left) * (Math.log10(size) - logMin) / (logMax - logMin || 1);
    const y = time => bottom - (bottom - top) * time / maxTime;
    const coordinates = series => series.map(point => `${x(point.size)},${y(point.median)}`).join(' ');
    const figure = document.createElement('figure');
    const caption = document.createElement('figcaption');
    caption.textContent = model;
    figure.append(caption);
    const svg = document.createElementNS('http://www.w3.org/2000/svg', 'svg');
    svg.setAttribute('viewBox', '0 0 560 254');
    svg.setAttribute('role', 'img');
    svg.setAttribute('aria-label', `${operation}, ${model}`);
    svg.style.setProperty('--series', colors[model]);

    let picture = `<path class="axis" d="M${left} ${top}V${bottom}H${right}"/>`;
    for (let tick = 0; tick <= 4; tick++) {
        const value = tick * maxTime / 4;
        picture += `<line class="grid" x1="${left}" y1="${y(value)}" x2="${right}" y2="${y(value)}"/>` +
                   `<text x="${left - 8}" y="${y(value) + 4}" text-anchor="end">${format(value)}</text>`;
    }
    for (let power = Math.ceil(logMin); power <= Math.floor(logMax); power++) {
        const size = 10 ** power;
        picture += `<line class="grid" x1="${x(size)}" y1="${top}" x2="${x(size)}" y2="${bottom}"/>` +
                   `<text x="${x(size)}" y="${bottom + 19}" text-anchor="middle">${format(size)}</text>`;
    }
    picture += `<text x="${left}" y="12">нс / операция</text>` +
               `<text x="${(left + right) / 2}" y="246" text-anchor="middle">Число записей · лог. шкала</text>`;
    if (control.length) picture += `<polyline class="control" points="${coordinates(control)}"/>`;
    picture += `<polyline class="series" points="${coordinates(points)}"/>`;
    for (const point of points) {
        picture += `<circle class="point" cx="${x(point.size)}" cy="${y(point.median)}" r="3.2"><title>` +
                   `${format(point.size)} записей · ${format(point.count)} операций в серии\n` +
                   `Медиана ${format(point.median)} нс · минимум ${format(point.minimum)} · максимум ${format(point.maximum)}` +
                   `</title></circle>`;
    }
    svg.innerHTML = picture;
    figure.append(svg);
    return figure;
}

for (const [operation, series] of groups) {
    const control = series.get('Контрольный цикл') ?? [];
    const compared = series.has('std::map');
    const all = Array.from(series.values()).flat();
    const minSize = Math.min(...all.map(point => point.size));
    const maxSize = Math.max(...all.map(point => point.size));
    const maximum = Math.max(...all.map(point => point.median), .01);
    const step = 10 ** Math.floor(Math.log10(maximum / 4));
    const maxTime = 4 * step * Math.ceil(maximum / (4 * step));
    const card = document.createElement('article');
    card.id = `operation-${operations.childElementCount + 1}`;
    const title = document.createElement('h3');
    title.textContent = operation;
    card.append(title);

    const panels = document.createElement('div');
    panels.className = 'panels';
    for (const [model, points] of series) {
        if (model === 'Контрольный цикл') continue;
        panels.append(chart(operation, model, points, control, minSize, maxSize, maxTime));
    }
    card.append(panels);
    if (control.length) {
        const note = document.createElement('p');
        note.className = 'note';
        note.textContent = 'Пунктир показывает стоимость контрольного цикла с чтением счётчика и защитой от оптимизации.';
        card.append(note);
    }
    (compared ? comparison : individual).append(card);

    const link = document.createElement('a');
    link.href = `#${card.id}`;
    link.textContent = operation;
    operations.append(link);
}
