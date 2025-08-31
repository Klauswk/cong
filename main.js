window.onload = (event) => {
  const context = canvas.getContext("2d");
  const ball_radius = 30;
  const WCOL = 80; 
  const WROW = 60;
  const SPREAD_SIZE = 3;
  const BLOCK_HEIGHT = WROW * SPREAD_SIZE;
  const BLOCK_WIDTH = WCOL;
  let xpos = 0; 
  let ypos = 0;
  let ball_posy = canvas.height / 2;
  let ball_posx = canvas.width / 2 ;
  let width = BLOCK_WIDTH;
  let height = BLOCK_HEIGHT;
  let lastTick = undefined;
  let velx = 0.5;
  let ball_velx = 0.5;
  let ball_vely = 0.5;

  let vely = 0.5;

  var pressedKeys = {};
  window.onkeyup = function(e) { pressedKeys[e.keyCode] = false; }
  window.onkeydown = function(e) { pressedKeys[e.keyCode] = true; }

  function update(timestamp) {
    if (lastTick === undefined) {
      lastTick = timestamp;
    }

    let elapsed = timestamp - lastTick;

    if (pressedKeys[72] && xpos > 0) {
      xpos -= velx * elapsed; 
    } else if (pressedKeys[76] && xpos + width < canvas.width) {
      xpos += velx * elapsed;
    } else if (pressedKeys[75] && ypos > 0) {
      ypos -= vely * elapsed; 
    } else if (pressedKeys[74] && ypos + height < canvas.height) {
      ypos += vely * elapsed;
    }
    if (ball_posx - ball_radius < 0) {
      ball_velx *= -1;
    } else if (ball_posx + ball_radius > canvas.width) {
      ball_velx *= -1;
    }
    
    if (ball_posy - ball_radius < 0) {
      ball_vely *= -1;
    } else if (ball_posy + ball_radius > canvas.height) {
      ball_vely *= -1;
    }

    ball_posx += ball_velx * elapsed;
    ball_posy += ball_vely * elapsed;

    render(timestamp);
    lastTick = timestamp;
    window.requestAnimationFrame(update);
  }

  function render(timestamp) {
    clearCanvas();
    renderPlayer(xpos, ypos);
    renderBall(ball_posx, ball_posy);
  }

  function clearCanvas() {
    context.fillStyle = "green"; 
    context.fillRect(0, 0, canvas.width, canvas.height); 
    
    context.fillStyle = "purple"; 
    context.beginPath();
    for (var i = 0; i < WCOL; i++) {
      context.moveTo(WCOL * i, 0);
      context.lineTo(WCOL*i, canvas.height);
      context.stroke();
    }
    for (var i = 0; i < WROW; i++) {
      context.moveTo(0, WROW * i);
      context.lineTo(canvas.width, WROW*i);
      context.stroke();
    }
  }

  function renderBall(xpos, ypos) {
    context.fillStyle = "blue"; 
    context.beginPath();
    context.arc(xpos, ypos, ball_radius, 0, 2 * Math.PI);
    context.fill();
  }

  function renderPlayer(xpos, ypos) {
    let squareCenterX = xpos + width;
    let squareCenterY = ypos + height / 2;
    //var distance = Math.sqrt(Math.pow(ball_posx - squareCenterX, 2) + Math.pow(squareCenterY  - ball_posy, 2)) - ball_radius;
    var ball_cordx = Math.round(ball_posx / WCOL);
    var ball_cordy = Math.round(ball_posy / WROW);
    var p_cordx = Math.round(squareCenterX / WCOL);
    var p_cordy = Math.round(squareCenterY / WROW);
    var spreadSize = Math.round(SPREAD_SIZE / 2);
    for (var i = -spreadSize; i < spreadSize; i++) {
      if (ball_cordx  <= p_cordx && ball_cordy == p_cordy + i) {
        ball_velx *= -1;  
        context.fillStyle = "yellow";
      } else {
        context.fillStyle = "red"; 
      }
    }
    context.fillRect(xpos, ypos, width, height);
    context.fillStyle = "purple";
    context.beginPath();
    context.arc(squareCenterX, squareCenterY, 3, 0, 2 * Math.PI);
    context.fill();
  }

  window.requestAnimationFrame(update);
}
