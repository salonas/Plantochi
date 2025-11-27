import React, { useState, useEffect } from 'react';
import './App.css';

// Importamos las imágenes
import imgHappy from './assets/happy.png';
import imgThirsty from './assets/thirsty.png';
import imgDrowning from './assets/drowning.png';
import imgDead from './assets/dead.png';

function App() {
  const [data, setData] = useState(null);
  const [loading, setLoading] = useState(true);
  const [watering, setWatering] = useState(false);

  // URL DE TU API (DuckDNS)
  const API_URL = "";

  const fetchData = async () => {
    try {
      const res = await fetch(`${API_URL}/status`);
      const json = await res.json();
      setData(json);
      setLoading(false);
    } catch (error) {
      console.error("Error conectando:", error);
    }
  };

  const handleWater = async () => {
    setWatering(true);
    try {
      await fetch(`${API_URL}/water`, { method: 'POST' });
      setTimeout(() => {
        setWatering(false);
        fetchData();
      }, 4000);
    } catch (e) {
      alert("Error al intentar regar (X_X)");
      setWatering(false);
    }
  };

  useEffect(() => {
    fetchData();
    const interval = setInterval(fetchData, 5000);
    return () => clearInterval(interval);
  }, []);

  const getPlantImage = () => {
    if (!data) return null;
    
    if (data.mood === 'thirsty') return imgThirsty;
    if (data.mood === 'drowning') return imgDrowning;
    
    return imgHappy; 
  };

  const getEstadoEspanol = (moodEnIngles) => {
    switch(moodEnIngles) {
      case 'happy': return "FELIZ (^-^)";
      case 'thirsty': return "SEDIENTO (UqU)";
      case 'drowning': return "AHOGADO (T_T)";
      case 'dead': return "CRÍTICO (x_x)";
      default: return moodEnIngles.toUpperCase();
    }
  };

  const getTextoSuelo = (valor) => {
    if (valor > 800) return "MUY SECO";
    if (valor < 350) return "ENCHARCADO";
    return "HUMEDO OK";
  };

  return (
    <div className="app-container">
      <div className="plantochi-card">
        <h1 className="title">PLANTOCHI v2.0</h1>

        <div className="screen">
          {loading ? (
            <p className="loading-text">CONECTANDO...</p>
          ) : (
            <>
              <img src={getPlantImage()} alt="Estado Planta" className="avatar" />    
              <h2 className="mood-text">
                 ESTADO: {getEstadoEspanol(data.mood)}
              </h2>
              
              <div className="stats-grid">
                <div className="stat-item">Temp: {data.temp}°C</div>
                <div className="stat-item">Humedad: {data.humedad}%</div>
                
                <div className="stat-item" style={{gridColumn: 'span 2'}}>
                   Suelo: {getTextoSuelo(data.suelo)}
                </div>

                <div className="stat-item" style={{gridColumn: 'span 2', borderTop: 'none', color: data.tanque === 1 ? '#0f380f' : '#d32f2f'}}>
                  Tanque: <strong>{data.tanque === 1 ? "[====] LLENO" : "[    ] VACIO"}</strong>
                </div>
              </div>
            </>
          )}
        </div>

        <button 
          className="btn-water"
          onClick={handleWater}
          disabled={loading || watering || (data && data.tanque === 0)}
        >
          {watering ? 'REGANDO...' : 'DAR AGUA'}
        </button>
        
        {data && data.tanque === 0 && (
          <p className="alert-msg">(!) ALERTA: TANQUE VACIO (!)</p>
        )}
      </div>
    </div>
  );
}

export default App;