import { head } from "@vercel/blob";
import { isAuthorized } from "../lib/auth";
import { isValidBlobPath } from "../lib/paths";

export async function GET(request: Request): Promise<Response> {
    if (!isAuthorized(request)) {
        return Response.json(
            { error: "Unauthorized" },
            { status: 401 }
        );
    }

    const pathname = new URL(request.url)
        .searchParams.get("pathname");

    if (!pathname || !isValidBlobPath(pathname)) {
        return Response.json(
            { error: "Invalid pathname" },
            { status: 400 }
        );
    }

    try {
        const blob = await head(pathname);

        return Response.json({
            pathname: blob.pathname,
            size: blob.size,
            contentType: blob.contentType,
            etag: blob.etag,
            uploadedAt: blob.uploadedAt
        });
    } catch (error) {
        console.error("Blob info failed:", error);

        return Response.json(
            { error: "Blob not found or unavailable" },
            { status: 404 }
        );
    }
}
