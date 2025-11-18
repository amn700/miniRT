import re
import requests
from urllib.parse import urljoin
import os

def extract_video_links(url):
    # Download page
    response = requests.get(url)
    response.raise_for_status()
    html = response.text

    # Regex to catch video file URLs
    VIDEO_EXTENSIONS = r"(mp4|webm|mov|mkv|ogg)"
    pattern = rf'https?://[^"\']+\.{VIDEO_EXTENSIONS}'

    # Find absolute URLs
    links = re.findall(pattern, html)

    # Also catch relative URLs inside <video> tags
    relative_pattern = rf'<video[^>]+src="([^"]+\.{VIDEO_EXTENSIONS})"'
    relative_links = [urljoin(url, match) for match in re.findall(relative_pattern, html)]

    return list(set(links + relative_links))

def download_videos(video_links, output_folder="videos"):
    os.makedirs(output_folder, exist_ok=True)

    for link in video_links:
        filename = os.path.join(output_folder, link.split("/")[-1])
        print(f"Downloading: {link} → {filename}")

        r = requests.get(link, stream=True)
        with open(filename, "wb") as f:
            for chunk in r.iter_content(chunk_size=8192):
                f.write(chunk)

    print("Done!")

# -------- USE --------
site = input("Enter website URL: ")

videos = extract_video_links(site)

print("\nFound videos:")
for v in videos:
    print(" •", v)

choice = input("\nDownload them? (y/n): ")

if choice.lower() == "y":
    download_videos(videos)
