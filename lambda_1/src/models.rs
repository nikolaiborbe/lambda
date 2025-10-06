use std::collections::HashMap;
pub struct Market {
  pub id: u64,
  pub slug: String,
  pub clob_token_ids: Vec<String>,
  pub volume: f64,
}

impl Market {
  pub fn new(m: &HashMap<String, serde_json::Value>) -> Market {
    Market {
      id: m
        .get("id")
        .and_then(|i| i.as_str())
        .and_then(|i| i.parse::<u64>().ok())
        .expect("Failed to convert id to u64"),
      slug: m.get("slug").unwrap().to_string(),
      clob_token_ids: serde_json::from_str(m.get("clobTokenIds").unwrap().as_str().unwrap())
        .unwrap(),
      volume: m
        .get("volume")
        .and_then(|v| v.as_str())
        .and_then(|v| v.parse::<f64>().ok())
        .expect("failed to parse to f64")
    }
  }
}

/* pub struct Side {
  pub buy: bool,
  pub sell: bool
} */

pub struct Rider {
  pub name: String,
  pub age: u8,
  pub height: u8,
}

impl Rider {
  pub fn new(name: &str, age: u8, height: u8) -> Self {
    Self {
      name: name.to_string(),
      age,
      height,
    }
  }
}
