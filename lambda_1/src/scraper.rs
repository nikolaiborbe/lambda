use anyhow::Result;
use reqwest;

pub async fn scrape(link: &str) -> Result<String> {
  let body = reqwest::get(link).await?.text().await?;
  println!("{:?}", body);
  Ok(body)
}
