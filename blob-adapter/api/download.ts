import { get } from "@vercel/blob";
import { isAuthorized } from "../lib/auth";
import { isValidBlobPath } from "../lib/paths";

export async function GET(request: Request): Promise<Response> {
    if (!isAuthorized(request)) {
        return new Response("Unauthorized", { status: 401 });
    }

    const pathname = new URL(request.url)
        .searchParams.get("pathname");

    if (!pathname || !isValidBlobPath(pathname)) {
        return new Response("Invalid pathname", { status: 400 });
    }

    try {
        const result = await get(pathname, {
            access: "private"
        });

        if (!result || result.statusCode !== 200 || !result.stream) {
            return new Response("Not found", { status: 404 });
        }

        return new Response(result.stream, {
            status: 200,
            headers: {
                "Content-Type": result.blob.contentType ?? "application/octet-stream",
                "Content-Length": String(result.blob.size),
                "ETag": result.blob.etag,
                "Cache-Control": "private, no-store"
            }
        });
    } catch (error) {
        console.error("Blob download failed:", error);

        return new Response("Blob unavailable", { status: 502 });
    }
}
