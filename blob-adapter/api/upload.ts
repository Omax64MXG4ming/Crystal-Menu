import { put } from "@vercel/blob";
import { randomUUID } from "node:crypto";
import { isAuthorized } from "../lib/auth";

const MAX_SIZE = 4 * 1024 * 1024;

const MIME_TYPES: Record<string, string> = {
    "image/png": "png",
    "image/jpeg": "jpg",
    "image/webp": "webp"
};

export async function POST(request: Request): Promise<Response> {
    if (!isAuthorized(request)) {
        return Response.json(
            { error: "Unauthorized" },
            { status: 401 }
        );
    }

    const levelId = request.headers.get("x-neo-level-id");
    const contentType = request.headers
        .get("content-type")
        ?.split(";")[0]
        .trim()
        .toLowerCase();

    if (!levelId || !/^[1-9][0-9]*$/.test(levelId)) {
        return Response.json(
            { error: "Invalid level ID" },
            { status: 400 }
        );
    }

    const extension = contentType
        ? MIME_TYPES[contentType]
        : undefined;

    if (!extension) {
        return Response.json(
            { error: "Unsupported image type" },
            { status: 415 }
        );
    }

    const contentLength = Number(
        request.headers.get("content-length") ?? 0
    );

    if (contentLength > MAX_SIZE) {
        return Response.json(
            { error: "Image too large" },
            { status: 413 }
        );
    }

    const bytes = new Uint8Array(await request.arrayBuffer());

    if (bytes.byteLength === 0 || bytes.byteLength > MAX_SIZE) {
        return Response.json(
            { error: "Invalid image size" },
            { status: 413 }
        );
    }

    const pathname =
        `uploads/${levelId}/${randomUUID()}.${extension}`;

    try {
        const blob = await put(pathname, bytes, {
            access: "private",
            contentType,
            addRandomSuffix: false
        });

        return Response.json({
            success: true,
            pathname: blob.pathname,
            size: bytes.byteLength,
            contentType: blob.contentType,
            etag: blob.etag
        });
    } catch (error) {
        console.error("Blob upload failed:", error);

        return Response.json(
            { error: "Blob upload failed" },
            { status: 502 }
        );
    }
}
