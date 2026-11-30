let invoices = []
const search = document.getElementById('search');
const list = document.createElement('list');


function show(){
    list.textContent = '';
    const word = search.value.toLowerCase();


    invoices
    .filter(i => i.customer.toLowerCase().includes(word))
    .forEach(i => {
        const li = document.createElement('li');
        li.textContent = 
        `#${i.id} ${i.customer} (${i.date}): KSh ${i.total.toFixed(2)}`;
        list.appendChild(li);

    });

    if(!list.Children.length) list.textContent = 'No invoice found';
    
}

search.addEventListener('input', show);

fetch('/api/invoices')
.then(r => r.json())
.then(data => {
    invoices = data;
    show();
})

.catch(() => list.textContent = 'Could not load invoices.');