mod models;
mod scraper;

pub use crate::models::{Market, Rider};
pub use crate::scraper::scrape;

use anyhow::Result;
use serde_json;
use std::collections::HashMap;

#[tokio::main]
async fn main() -> Result<()> {
  let resp: Vec<HashMap<String, serde_json::Value>> = request("https://gamma-api.polymarket.com/markets?slug=will-jd-vance-win-the-2028-us-presidential-election").await?;
  /*   let () = pretty_print(&map).unwrap(); */
  /*   println!({:?}, map.get("slug")); */

  let market = Market::new(&resp[0]);

  /*   get_rider("tadej-pogacar").await; */

  println!("{:?}", market.id);

  /*   let rider = Rider::new("test", 8, 160);
  println!("{}", rider.age); */

  Ok(())
}

/// rider name is given by first_name-last_name
async fn get_rider(name: &str) {
  // scrape
  print!("test");
  println!("{}", name);
  let r = "https://www.procyclingstats.com/rider/tadej-pogacar";
  let data = scrape(r);
  println!("{:?}", data.await);
}

fn pretty_print(m: &HashMap<String, serde_json::Value>) {
  println!(
    "{}",
    serde_json::to_string_pretty(m).expect("Failed to prettiefy the JSON")
  );
}

async fn request(str: &str) -> Result<Vec<HashMap<String, serde_json::Value>>, reqwest::Error> {
  let resp = reqwest::get(str)
    .await?
    .json::<Vec<HashMap<String, serde_json::Value>>>()
    .await?;
  Ok(resp)
}
