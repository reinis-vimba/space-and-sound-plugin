const express = require('express');
const app = express();
const port = 3000;


app.get('/grid', (req, res) => {
    const content = [
        {
            "AnchorID": 1,
        },
        {
        "AnchorID": 2,
        },
    ]
    res.send(content);
});

app.listen(port, () => {
    console.log(`Server listening at http://localhost:${port}`);
});   